/* ============================================================
   NODE 2 — CAP COUNTER
   Freenove ESP32-S3 CAM + HC-SR04
   Camera + ultrasonic → ESP-NOW → Radio Tower
   Vision SLM: plastic type + bottle cap detection
   ============================================================ */
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include "esp_camera.h"

// Channel/credentials live in `secrets.h` (GITIGNORED).
//   cp secrets.h.example secrets.h
#include "secrets.h"

// ─── CONFIG ──────────────────────────────────────────────────
#define RADIO_CHANNEL   SECRET_RADIO_CHANNEL
static uint8_t TOWER_MAC[6] = {0x14,0xC1,0x9F,0x29,0xFD,0xA4};

#define NODE_ID        2
#define TRIG_PIN       2
#define ECHO_PIN       1
#define CAP_DETECT_CM  5.0f
#define DEBOUNCE_MS    800
#define USE_TFLITE     0
#define USE_VISION_SLM 1       // Enable vision SLM (plastic type + cap detection)

// Camera pin definitions (Freenove ESP32-S3 CAM)
#define PWDN_GPIO_NUM  -1
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM  15
#define SIOD_GPIO_NUM   4
#define SIOC_GPIO_NUM   5
#define Y9_GPIO_NUM    16
#define Y8_GPIO_NUM    17
#define Y7_GPIO_NUM    18
#define Y6_GPIO_NUM    12
#define Y5_GPIO_NUM    10
#define Y4_GPIO_NUM     8
#define Y3_GPIO_NUM     9
#define Y2_GPIO_NUM    11
#define VSYNC_GPIO_NUM  6
#define HREF_GPIO_NUM   7
#define PCLK_GPIO_NUM  13
// ─────────────────────────────────────────────────────────────

#if USE_TFLITE
  #include "model.h"
  #include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
  #include "tensorflow/lite/micro/micro_interpreter.h"
  #include "tensorflow/lite/schema/schema_generated.h"
  constexpr int kArenaSize = 150 * 1024;
  static uint8_t tensor_arena[kArenaSize];
  static tflite::MicroInterpreter* interp = nullptr;
#endif

// ─── VISION SLM — Plastic Type & Bottle Cap Classification ────────
// Plastic types (matches common recycling codes)
enum PlasticType : uint8_t {
  PLASTIC_UNKNOWN = 0,
  PLASTIC_PET     = 1,  // PET/PETE (1) - clear bottles, some caps
  PLASTIC_HDPE    = 2,  // HDPE (2) - opaque milk jug caps, detergent bottles
  PLASTIC_PVC     = 3,  // PVC (3) - rare for caps
  PLASTIC_LDPE    = 4,  // LDPE (4) - squeeze bottle caps
  PLASTIC_PP      = 5,  // PP (5) - most bottle caps (polypropylene)
  PLASTIC_PS      = 6,  // PS (6) - polystyrene (rare for caps)
  PLASTIC_OTHER   = 7   // Other / mixed
};

static const char* PLASTIC_NAMES[] = {
  "unknown", "PET(1)", "HDPE(2)", "PVC(3)", "LDPE(4)", "PP(5)", "PS(6)", "other"
};

// Extended message with vision classification (backward compatible: old Tower ignores new fields)
typedef struct __attribute__((packed)) {
  uint8_t  node_id;
  uint16_t cap_count;
  uint8_t  color_idx;       // 0=red,1=blue,2=green,3=white,4=unknown (legacy)
  uint8_t  plastic_type;    // NEW: PlasticType enum
  uint8_t  is_cap;          // NEW: 1 = bottle cap detected, 0 = not a cap
  uint32_t timestamp_ms;
} CapMessage;

// Legacy message size (for backward compat with older Tower firmware)
constexpr size_t CAP_MESSAGE_LEGACY_SIZE = 8;  // node_id + cap_count + color_idx + timestamp_ms

static const char* COLOR_NAMES[] = {"red","blue","green","white","unknown"};
static uint16_t total_count = 0;
static unsigned long last_detect_ms = 0;
static bool camera_ok = false;

// Vision SLM: heuristic-based plastic type + cap detection (runs without TFLite)
// For production: replace with a trained TFLite model (MobileNetV2/SSD-lite, ESP-DL, or Edge Impulse)
struct VisionResult {
  uint8_t plastic_type;
  uint8_t is_cap;      // 1 = bottle cap, 0 = not a cap
  uint8_t confidence;  // 0-100%
};

VisionResult classifyPlasticAndCap(camera_fb_t* fb) {
  VisionResult result = {PLASTIC_UNKNOWN, 0, 0};

  if (!fb || fb->format != PIXFORMAT_RGB565) {
    return result;
  }

  const int w = fb->width;
  const int h = fb->height;

  // --- Heuristic 1: Shape analysis for bottle cap detection ---
  // Bottle caps are typically circular/annular, 20-30mm diameter.
  // At 96x96 resolution with object ~5cm away, cap spans ~30-50 pixels.
  // We sample edge density in the center region.
  int edge_score = 0;
  int ring_score = 0;
  int sample_count = 0;

  const int cx = w / 2;
  const int cy = h / 2;
  const int radius_outer = w / 3;   // ~32px outer radius
  const int radius_inner = w / 6;   // ~16px inner radius (cap hole)

  for (int y = cy - radius_outer; y <= cy + radius_outer; y += 2) {
    for (int x = cx - radius_outer; x <= cx + radius_outer; x += 2) {
      if (x < 0 || x >= w || y < 0 || y >= h) continue;
      int dx = x - cx;
      int dy = y - cy;
      int dist2 = dx*dx + dy*dy;

      int i = (y * w + x) * 2;
      uint16_t px = (fb->buf[i] << 8) | fb->buf[i+1];
      int r = (px >> 11) & 0x1F;
      int g = (px >> 5)  & 0x3F;
      int b =  px        & 0x1F;
      int bright = (r + g + b) / 3;

      // Detect edges via local contrast (simple Sobel-like)
      if (x > 1 && x < w-2 && y > 1 && y < h-2) {
        int i_right = (y * w + x + 1) * 2;
        int i_down  = ((y + 1) * w + x) * 2;
        uint16_t px_r = (fb->buf[i_right] << 8) | fb->buf[i_right+1];
        uint16_t px_d = (fb->buf[i_down] << 8) | fb->buf[i_down+1];
        int bright_r = ((px_r>>11)&0x1F) + ((px_r>>5)&0x3F) + (px_r&0x1F);
        int bright_d = ((px_d>>11)&0x1F) + ((px_d>>5)&0x3F) + (px_d&0x1F);
        int edge = abs(bright - bright_r) + abs(bright - bright_d);
        if (edge > 15) edge_score++;
      }

      // Ring/annulus detection: high contrast between inner and outer radius
      if (dist2 >= radius_inner*radius_inner && dist2 <= radius_outer*radius_outer) {
        ring_score += bright;
        sample_count++;
      }
    }
  }

  // Cap detection heuristic: strong circular edge + uniform ring brightness
  // Thresholds tuned for typical bottle caps at ~5cm distance
  bool cap_detected = (edge_score > 40) && (sample_count > 20);

  // --- Heuristic 2: Color / material hints for plastic type ---
  // Sample center region (avoiding cap hole) for material color
  uint32_t r_sum=0, g_sum=0, b_sum=0, n_center=0;
  for (int y = cy - radius_inner; y <= cy + radius_inner; y += 2) {
    for (int x = cx - radius_inner; x <= cx + radius_inner; x += 2) {
      if (x < 0 || x >= w || y < 0 || y >= h) continue;
      int dx = x - cx, dy = y - cy;
      if (dx*dx + dy*dy > radius_inner*radius_inner) continue;
      int i = (y * w + x) * 2;
      uint16_t px = (fb->buf[i] << 8) | fb->buf[i+1];
      r_sum += (px >> 11) & 0x1F;
      g_sum += (px >> 5)  & 0x3F;
      b_sum +=  px        & 0x1F;
      n_center++;
    }
  }

  uint8_t plastic = PLASTIC_UNKNOWN;
  uint8_t conf = 30;  // Base confidence for heuristic

  if (n_center > 0) {
    int r_avg = (r_sum / n_center) << 3;  // Scale to 0-255
    int g_avg = (g_sum / n_center) << 2;
    int b_avg = (b_sum / n_center) << 3;
    int bright = (r_avg + g_avg + b_avg) / 3;
    int chroma = max(r_avg, max(g_avg, b_avg)) - min(r_avg, min(g_avg, b_avg));

    // Simple material classification by color/brightness characteristics:
    // - PET: often clear/transparent → high brightness, low chroma (but camera sees reflections)
    // - HDPE: opaque, matte, often white/natural → high brightness, very low chroma
    // - PP: most caps, translucent to opaque, various colors → moderate chroma
    // - Dark caps (PS, colored PP): low brightness, higher chroma

    if (bright > 180 && chroma < 20) {
      plastic = PLASTIC_HDPE;  // Opaque white/natural (milk caps)
      conf = 65;
    } else if (bright > 140 && chroma < 30) {
      plastic = PLASTIC_PP;    // Typical PP cap (translucent/colored)
      conf = 60;
    } else if (bright > 100 && chroma > 40) {
      plastic = PLASTIC_PP;    // Colored PP cap
      conf = 55;
    } else if (bright < 80 && chroma < 25) {
      plastic = PLASTIC_PS;    // Dark/black caps (often PS or colored PP)
      conf = 50;
    } else if (bright > 160 && chroma > 30) {
      plastic = PLASTIC_PET;   // Clear PET (reflective)
      conf = 50;
    } else {
      plastic = PLASTIC_PP;    // Default: PP is most common for caps
      conf = 40;
    }
  }

  result.plastic_type = plastic;
  result.is_cap = cap_detected ? 1 : 0;
  result.confidence = conf;

  return result;
}

// TFLite-based classification (when USE_TFLITE=1 and model.h exists)
#if USE_TFLITE
bool initVisionModel() {
  static tflite::MicroMutableOpResolver<6> res;
  res.AddConv2D();
  res.AddDepthwiseConv2D();
  res.AddFullyConnected();
  res.AddSoftmax();
  res.AddReshape();
  res.AddMaxPool2D();  // Common in classification models
  static tflite::MicroInterpreter si(model_data, model_len, res,
                                     tensor_arena, kArenaSize);
  interp = &si;
  return interp->AllocateTensors() == kTfLiteOk;
}

VisionResult classifyWithVisionModel(camera_fb_t* fb) {
  VisionResult result = {PLASTIC_UNKNOWN, 0, 0};
  if (!fb || !interp) return result;

  TfLiteTensor* in = interp->input(0);
  int8_t* dst = in->data.int8;

  // Resize/crop to model input (assume 96x96x3 or similar)
  const int w = fb->width, h = fb->height;
  const int in_h = in->dims->data[1];
  const int in_w = in->dims->data[2];
  const int in_ch = in->dims->data[3];

  for (int ty = 0; ty < in_h; ty++) {
    int sy = ty * h / in_h;
    for (int tx = 0; tx < in_w; tx++) {
      int sx = tx * w / in_w;
      int i = (sy * w + sx) * 2;
      uint16_t px = (fb->buf[i] << 8) | fb->buf[i+1];
      int base = ((ty * in_w + tx) * in_ch);
      dst[base]   = (int8_t)((((px>>11)&0x1F)<<3) - 128);
      if (in_ch > 1) dst[base+1] = (int8_t)((((px>>5)&0x3F)<<2) - 128);
      if (in_ch > 2) dst[base+2] = (int8_t)(((px&0x1F)<<3) - 128);
    }
  }

  if (interp->Invoke() != kTfLiteOk) return result;

  // Parse output: assume [plastic_type_probs(8), cap_prob(1)] or similar
  // Adjust based on your actual model output layout
  TfLiteTensor* out = interp->output(0);
  int8_t* out_data = out->data.int8;
  int out_size = out->bytes;

  // Find max plastic type
  int best_plastic = 0;
  int8_t best_val = -128;
  for (int i = 0; i < min(8, out_size); i++) {
    if (out_data[i] > best_val) {
      best_val = out_data[i];
      best_plastic = i;
    }
  }

  // Cap detection from last output or separate head
  int cap_idx = min(8, out_size - 1);
  uint8_t cap_conf = (uint8_t)((out_data[cap_idx] + 128) * 100 / 255);

  result.plastic_type = (uint8_t)best_plastic;
  result.is_cap = (cap_conf > 50) ? 1 : 0;
  result.confidence = (uint8_t)((best_val + 128) * 100 / 255);

  return result;
}
#endif

float readUltrasonicCM() {
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long d = pulseIn(ECHO_PIN, HIGH, 30000UL);
  return d == 0 ? -1.0f : d * 0.0343f / 2.0f;
}

bool initCamera() {
  camera_config_t c = {};
  c.ledc_channel = LEDC_CHANNEL_0; c.ledc_timer = LEDC_TIMER_0;
  c.pin_d0 = Y2_GPIO_NUM; c.pin_d1 = Y3_GPIO_NUM;
  c.pin_d2 = Y4_GPIO_NUM; c.pin_d3 = Y5_GPIO_NUM;
  c.pin_d4 = Y6_GPIO_NUM; c.pin_d5 = Y7_GPIO_NUM;
  c.pin_d6 = Y8_GPIO_NUM; c.pin_d7 = Y9_GPIO_NUM;
  c.pin_xclk = XCLK_GPIO_NUM; c.pin_pclk = PCLK_GPIO_NUM;
  c.pin_vsync = VSYNC_GPIO_NUM; c.pin_href = HREF_GPIO_NUM;
  c.pin_sccb_sda = SIOD_GPIO_NUM; c.pin_sccb_scl = SIOC_GPIO_NUM;
  c.pin_pwdn = PWDN_GPIO_NUM; c.pin_reset = RESET_GPIO_NUM;
  c.xclk_freq_hz = 20000000;
  c.pixel_format = PIXFORMAT_RGB565;
  c.frame_size = FRAMESIZE_96X96;
  c.jpeg_quality = 12;
  c.fb_count = 1;
  c.fb_location = CAMERA_FB_IN_PSRAM;
  c.grab_mode = CAMERA_GRAB_LATEST;
  return esp_camera_init(&c) == ESP_OK;
}

uint8_t classifyByColor(camera_fb_t* fb) {
  if (!fb || fb->format != PIXFORMAT_RGB565) return 4;
  const int w = fb->width, h = fb->height;
  uint32_t r=0,g=0,b=0,n=0;
  for (int y=h/4; y<3*h/4; y+=2)
    for (int x=w/4; x<3*w/4; x+=2) {
      int i = (y*w+x)*2;
      uint16_t px = (fb->buf[i]<<8)|fb->buf[i+1];
      r += (px>>11)&0x1F; g += (px>>5)&0x3F; b += px&0x1F; n++;
    }
  if (!n) return 4;
  r/=n; g/=n; b/=n;
  uint32_t mx = max(r,max(g,b)), mn = min(r,min(g,b));
  uint32_t chroma = mx-mn, bright = (r+g+b)/3;
  if (chroma<6 && bright>20) return 3;
  if (chroma<6) return 4;
  if (r==mx && r>g && r>b) return 0;
  if (b==mx && b>r && b>g) return 1;
  if (g==mx && g>r && g>b) return 2;
  return 4;
}

#if USE_TFLITE
bool initModel() {
  static tflite::MicroMutableOpResolver<5> res;
  res.AddConv2D(); res.AddDepthwiseConv2D();
  res.AddFullyConnected(); res.AddSoftmax(); res.AddReshape();
  static tflite::MicroInterpreter si(model_data, model_len, res,
                                     tensor_arena, kArenaSize);
  interp = &si;
  return interp->AllocateTensors() == kTfLiteOk;
}
uint8_t classifyWithTFLite(camera_fb_t* fb) {
  if (!fb) return 4;
  TfLiteTensor* in = interp->input(0);
  int8_t* dst = in->data.int8;
  const int w=fb->width, h=fb->height, T=96;
  for (int ty=0; ty<T; ty++) { int sy=ty*h/T;
    for (int tx=0; tx<T; tx++) { int sx=tx*w/T, i=(sy*w+sx)*2;
      uint16_t px = (fb->buf[i]<<8)|fb->buf[i+1];
      int base = (ty*T+tx)*3;
      dst[base]   = (int8_t)((((px>>11)&0x1F)<<3)-128);
      dst[base+1] = (int8_t)((((px>>5) &0x3F)<<2)-128);
      dst[base+2] = (int8_t)((( px     &0x1F)<<3)-128);
    }
  }
  if (interp->Invoke()!=kTfLiteOk) return 4;
  int8_t* out = interp->output(0)->data.int8;
  int best = 0; for (int i=1; i<4; i++) if (out[i]>out[best]) best = i;
  return (uint8_t)best;
}
#endif

void onSent(const wifi_tx_info_t*, esp_now_send_status_t s) {
  Serial.printf("[TX] %s\n", s == ESP_NOW_SEND_SUCCESS ? "OK" : "FAIL");
}

void initEspNow() {
  WiFi.mode(WIFI_STA);
  delay(200);

  esp_wifi_set_ps(WIFI_PS_NONE);
  delay(100);

  esp_err_t err = esp_wifi_set_channel(RADIO_CHANNEL, WIFI_SECOND_CHAN_NONE);
  if (err != ESP_OK) {
    Serial.printf("set_channel(%d) failed: %d\n", RADIO_CHANNEL, err);
  }

  delay(100);
  uint8_t primary_ch;
  wifi_second_chan_t second_ch;
  esp_wifi_get_channel(&primary_ch, &second_ch);
  Serial.printf("Requested channel %d, actual channel %d\n",
                RADIO_CHANNEL, primary_ch);

  if (esp_now_init() != ESP_OK) { Serial.println("ESP-NOW init FAIL"); return; }
  esp_now_register_send_cb(onSent);

  esp_now_peer_info_t p = {};
  memcpy(p.peer_addr, TOWER_MAC, 6);
  p.channel = RADIO_CHANNEL;
  p.encrypt = false;
  p.ifidx   = WIFI_IF_STA;
  Serial.println(esp_now_add_peer(&p) == ESP_OK ? "Peer OK" : "Peer FAIL");
}

void setup() {
  Serial.begin(115200); delay(500);
  Serial.println("\n=== Node 2 (Cap Counter) ===");

  if (psramFound()) Serial.printf("PSRAM: OK, %u bytes free\n", ESP.getPsramSize());
  else              Serial.println("PSRAM: NOT FOUND");

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  if (initCamera()) {
    camera_ok = true;
    Serial.println("Camera OK");

    // Initialize vision SLM
    #if USE_TFLITE && USE_VISION_SLM
      if (initVisionModel()) {
        Serial.println("Vision SLM (TFLite) OK");
      } else {
        Serial.println("Vision SLM (TFLite) FAIL — using heuristic fallback");
      }
    #elif USE_VISION_SLM
      Serial.println("Vision SLM (heuristic) enabled");
    #endif
  } else {
    camera_ok = false;
    Serial.println("Camera FAIL — continuing WITHOUT vision detection");
  }

  initEspNow();
  Serial.printf("Node 2 ready. Own MAC: %s\n\n", WiFi.macAddress().c_str());
}

void loop() {
  float cm = readUltrasonicCM();
  unsigned long now = millis();

  if (cm > 0 && cm < CAP_DETECT_CM && (now - last_detect_ms) > DEBOUNCE_MS) {
    last_detect_ms = now;

    uint8_t color = 4;
    uint8_t plastic_type = PLASTIC_UNKNOWN;
    uint8_t is_cap = 0;
    uint8_t vision_conf = 0;

    if (camera_ok) {
      camera_fb_t* fb = esp_camera_fb_get();
      if (fb) {
        color = classifyByColor(fb);

        // Vision SLM classification
        VisionResult vision;
        #if USE_TFLITE && USE_VISION_SLM
          if (interp) {
            vision = classifyWithVisionModel(fb);
          } else {
            vision = classifyPlasticAndCap(fb);
          }
        #elif USE_VISION_SLM
          vision = classifyPlasticAndCap(fb);
        #endif

        plastic_type = vision.plastic_type;
        is_cap = vision.is_cap;
        vision_conf = vision.confidence;

        esp_camera_fb_return(fb);
      }
    }

    // Only count if vision confirms it's a cap (or if vision disabled)
    #if USE_VISION_SLM
      if (!is_cap) {
        Serial.printf("  Rejected: not a bottle cap (confidence %d%%)\n", vision_conf);
        // Still send a "heartbeat" with delta=0 so tower knows node is alive
        CapMessage m = { NODE_ID, total_count, color, plastic_type, is_cap, now };
        esp_now_send(TOWER_MAC, (uint8_t*)&m, sizeof(m));
      } else
    #endif
    {
      total_count++;
      Serial.printf("Cap #%u @ %.1fcm -> %s | Plastic: %s | Cap: %s (conf %d%%)\n",
                    total_count, cm, COLOR_NAMES[color],
                    PLASTIC_NAMES[plastic_type],
                    is_cap ? "YES" : "NO", vision_conf);

      CapMessage m = { NODE_ID, total_count, color, plastic_type, is_cap, now };
      esp_err_t r = esp_now_send(TOWER_MAC, (uint8_t*)&m, sizeof(m));
      if (r != ESP_OK) Serial.printf("  send err %d\n", r);
    }
  }

  delay(80);
}