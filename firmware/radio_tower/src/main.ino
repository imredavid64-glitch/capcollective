/* ============================================================
   RADIO TOWER — Central Hub
   ESP-NOW receive -> 2.8" ILI9341 touch screen + OLED + SD log
   + Supabase upload (WiFi).
   + Web server for live data viewing on local network.
   Touch tabs: STATS / LOG / SYSTEM.
   Camera presence prompt uses a skin-tone pixel heuristic. It is a
   convenience prompt, NOT biometric authentication or a security gate.
   ============================================================ */
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include "esp_camera.h"
#include <SPI.h>
#include <SD_MMC.h>
#include <Wire.h>
#include <Preferences.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <XPT2046_Touchscreen.h>
#include <Adafruit_SSD1306.h>
#include <HTTPClient.h>
#include <WebServer.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

// ─── LANGUAGE SUPPORT ─────────────────────────────────────────────
enum Language { LANG_EN = 0, LANG_HU = 1 };
static Language currentLang = LANG_EN;  // Default to English, can toggle

// English strings
struct LangStrings {
  const char* stats;
  const char* log;
  const char* system;
  const char* tap_to_skip;
  const char* place_hand;
  const char* near_camera;
  const char* status_waiting;
  const char* show_hand;
  const char* to_camera;
  const char* presence;
  const char* detected;
  const char* continuing;
  const char* skipped;
  const char* present;
  const char* match;
  const char* wifi_up;
  const char* wifi_down;
  const char* wifi_ok;
  const char* wifi_no;
  const char* sd_ok;
  const char* sd_no;
  const char* last_seen;
  const char* node;
  const char* events;
  const char* sent;
  const char* last_http;
  const char* uptime;
  const char* channel;
  const char* rss;
  const char* total;
  const char* color;
};

static const LangStrings lang_en = {
  "STATS", "LOG", "SYSTEM", "Tap to skip",
  "Place your HAND", "near the camera", "Status: waiting...",
  "Show your hand", "to the camera", "PRESENCE", "DETECTED",
  "CONTINUING", "SKIPPED", "PRESENT", "Match",
  "WIFI OK", "NO WIFI", "WIFI OK", "NO WIFI",
  "SD OK", "NO SD", "last seen", "Node",
  "Events", "Sent", "Last HTTP", "Uptime", "Chan", "RSSI",
  "Total", "Color"
};

static const LangStrings lang_hu = {
  "STATISZTEK", "LOG", "RENDSZER", "Érintsd a képernyőt",
  "Helyezd a KEZDET", "a kameránál", "Állapot: várakozás...",
  "Mutasd a kezed", "a kameránál", "JELENSSÉG", "MÉRZT",
  "FOLYTATÁS", "KIHAGYVA", "JELENT", "Egyeztetés",
  "WIFI OK", "NINCZ WIFI", "WIFI OK", "NINCZ WIFI",
  "SD OK", "NINCZ SD", "utolsó", "Csomópont",
  "Események", "Elküldve", "Utoljára HTTP", "Működés", "Csatorna", "RSSI",
  "Összesen", "Szín"
};

// Web server for live data
static WebServer server(80);

// ─── CONFIG ──────────────────────────────────────────────────
// Credentials live in `secrets.h`, which is GITIGNORED.
//   cp secrets.h.example secrets.h   then edit it.
// Do not commit real credentials to this file.
#include "secrets.h"
static const char* WIFI_SSID = SECRET_WIFI_SSID;
static const char* WIFI_PASS = SECRET_WIFI_PASS;
static const char* SB_URL    = SECRET_SB_URL;
static const char* SB_ANON   = SECRET_SB_ANON;
static const char* DEVICE_KEY = SECRET_DEVICE_KEY;   // shared secret checked by the Supabase insert policy

// Optional compile-time override, e.g. from platformio.ini build_flags.
#ifndef SUPABASE_UPLOAD_ENABLED
#define SUPABASE_UPLOAD_ENABLED 1
#endif

// ─── PIN MAP ─────────────────────────────────────────────────
// Camera uses GPIO 4-18 and the SD slot 38-40 (fixed on the Freenove board).
// 2.8" ILI9341 + XPT2046 touch share one SPI bus (SCK / MOSI / MISO).
#define TFT_SCK   21   // display SCK  and touch T_CLK
#define TFT_MOSI  14   // display SDI  and touch T_DIN
#define TOUCH_MISO 48  // touch T_DO  (display SKO/SDO stays UNCONNECTED)
#define TFT_CS    47
#define TFT_DC    41
#define TFT_RST   42
#define TOUCH_CS  44   // touch T_CS  (T_IRQ not wired; touch is polled)

#define OLED_SDA   1
#define OLED_SCL   2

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

#define TFT_W  320     // landscape (rotation 1)
#define TFT_H  240
#define OLED_W 128
#define OLED_H  64

// Touch calibration: raw XPT2046 values at the screen edges. If taps land in the
// wrong place, open the serial monitor (115200), tap the corners and adjust.
#define TS_X_MIN 3905   // measured with the corner-tap tool: both axes are inverted
#define TS_X_MAX  305
#define TS_Y_MIN 3777
#define TS_Y_MAX  211
#define TS_MIN_Z  300

// ─── TIMING ──────────────────────────────────────────────────
#define AUTO_ROTATE_MS      10000UL   // switch tabs by itself when nobody touched
#define TOUCH_HOLD_OFF_MS   30000UL   // ...for this long after the last tap
#define ACCESS_TIMEOUT_MS   60000UL

#define SKIN_TRIGGER_PCT     8
#define SKIN_HOLD_FRAMES     5
#define SKIN_SCAN_INTERVAL  150

// ─── EVENT BUFFER ────────────────────────────────────────────
#define MAX_EVENTS 100

// ─── EXTENDED MESSAGE FORMAT (Node 1 Vision SLM) ───────────────────
// Extended message with vision classification (backward compatible)
typedef struct __attribute__((packed)) {
  uint8_t  node_id;
  uint16_t cap_count;
  uint8_t  color_idx;       // 0=red,1=blue,2=green,3=white,4=unknown (legacy)
  uint8_t  plastic_type;    // NEW: PlasticType enum
  uint8_t  is_cap;          // NEW: 1 = bottle cap detected, 0 = not a cap
  uint32_t timestamp_ms;
} CapMessage;

// Legacy message size (for backward compat with older Node firmware)
constexpr size_t CAP_MESSAGE_LEGACY_SIZE = 8;  // node_id + cap_count + color_idx + timestamp_ms

// Plastic type names (must match Node 1 enum)
static const char* PLASTIC_NAMES[] = {
  "unknown", "PET(1)", "HDPE(2)", "PVC(3)", "LDPE(4)", "PP(5)", "PS(6)", "other"
};

struct Event {
  uint8_t  node_id;
  uint16_t cap_count;     // caps in this event (delta)
  uint8_t  color_idx;
  uint8_t  plastic_type;  // NEW
  uint8_t  is_cap;        // NEW
  uint32_t millis_at_rx;
  bool     uploaded;
};

static const char* COLOR_NAMES[] = {"red","blue","green","white","unknown"};
static const uint16_t COLOR_HUES[5] = {ILI9341_RED, ILI9341_BLUE, ILI9341_GREEN,
                                       ILI9341_WHITE, ILI9341_MAGENTA};
static Event event_buf[MAX_EVENTS];
static int event_head = 0;
static int event_count = 0;
static int upload_cursor = 0;
static int last_http_code = 0;

static uint32_t total_by_node[3] = {0,0,0};
static uint32_t color_counts[5]  = {0,0,0,0,0};
static uint32_t plastic_counts[8] = {0,0,0,0,0,0,0,0};  // NEW: per plastic type
static uint32_t cap_verified_counts[3] = {0,0,0};       // NEW: verified caps per node
static unsigned long last_rx_ms[3] = {0,0,0};

// Last raw cumulative count seen from each node, turning cumulative packets
// into per-event deltas. Persisted in flash so a tower reboot does not
// re-count a node's whole running total.
static int32_t last_raw[3] = {-1,-1,-1};      // -1 = never seen
static bool    raw_dirty = false;
static Preferences prefs;

// ESP-NOW callbacks run in the WiFi task, so onRecv() only copies the packet
// into this queue. loop() drains it and does all SD / screen / I2C work.
#define RX_QUEUE_LEN 32
static QueueHandle_t rx_queue = nullptr;

static Adafruit_ILI9341 tft(&SPI, TFT_DC, TFT_CS, TFT_RST);
static XPT2046_Touchscreen ts(TOUCH_CS);
static Adafruit_SSD1306 oled(OLED_W, OLED_H, &Wire, -1);

enum View : uint8_t { VIEW_STATS = 0, VIEW_LOG = 1, VIEW_SYSTEM = 2 };
static uint8_t  tft_view       = VIEW_STATS;
static bool     view_dirty     = true;
static int      log_scroll     = 0;
static unsigned long last_touch_ms = 0;
static unsigned long last_rotate_ms = 0;
static unsigned long last_tap_ms = 0;
static bool     serverStarted = false;  // track if web server is running

// ============================================================
//  TOUCH
// ============================================================
bool readTouch(int &x, int &y) {
  if (!ts.touched()) return false;
  TS_Point p = ts.getPoint();
  if (p.z < TS_MIN_Z) return false;
  // All-ones (x/y beyond 12 bits, z saturated) means T_DO is floating or the
  // touch controller is not wired: treat as "not touched".
  if (p.x > 4095 || p.y > 4095 || p.z >= 4095) {
    static unsigned long last_warn = 0;
    if (millis() - last_warn > 10000) {
      last_warn = millis();
      Serial.println("[TOUCH] saturated reading - check T_DO (GPIO48), T_CS (GPIO44), T_CLK/T_DIN wiring");
    }
    return false;
  }
  static unsigned long last_print = 0;
  if (millis() - last_print > 300) {
    last_print = millis();
    Serial.printf("[TOUCH] raw x=%d y=%d z=%d\n", p.x, p.y, p.z);
  }
  x = constrain(map(p.x, TS_X_MIN, TS_X_MAX, 0, TFT_W), 0, TFT_W - 1);
  y = constrain(map(p.y, TS_Y_MIN, TS_Y_MAX, 0, TFT_H), 0, TFT_H - 1);
  return true;
}

// ============================================================
//  CAMERA
// ============================================================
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
  c.frame_size = FRAMESIZE_QVGA;
  c.jpeg_quality = 12; c.fb_count = 1;
  c.fb_location = CAMERA_FB_IN_PSRAM;
  c.grab_mode = CAMERA_GRAB_LATEST;
  return esp_camera_init(&c) == ESP_OK;
}

// Rough presence heuristic: count pixels that fall inside a broad RGB
// "skin tone" box. This is lighting- and skin-tone-dependent, has false
// positives/negatives, and is not a biometric or security control.
int skinPixelPercent() {
  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb || fb->format != PIXFORMAT_RGB565) {
    if (fb) esp_camera_fb_return(fb);
    return -1;
  }

  const int w = fb->width, h = fb->height;
  int skin = 0, total = 0;

  const int x0 = w * 2 / 10;
  const int x1 = w * 8 / 10;
  const int y0 = h * 1 / 10;
  const int y1 = h * 9 / 10;

  for (int y = y0; y < y1; y += 3) {
    for (int x = x0; x < x1; x += 3) {
      int i = (y * w + x) * 2;
      uint16_t px = (fb->buf[i] << 8) | (fb->buf[i + 1]);
      int r = ((px >> 11) & 0x1F) << 3;
      int g = ((px >> 5)  & 0x3F) << 2;
      int b =  (px        & 0x1F) << 3;
      total++;

      bool is_skin = (r > 60 && g > 30 && b > 15 &&
                      r > g && r > b &&
                      (r - g) > 8 && (r - b) > 12 &&
                      abs(g - b) < 80);
      if (is_skin) skin++;
    }
  }

  esp_camera_fb_return(fb);
  return total > 0 ? (skin * 100 / total) : 0;
}

void showAccessScreen(const char* line1, const char* line2,
                      uint16_t color1, uint16_t color2) {
  tft.fillScreen(ILI9341_BLACK);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(3);
  tft.setCursor(12, 12);
  tft.println("RADIO TOWER");
  tft.drawFastHLine(0, 48, TFT_W, ILI9341_WHITE);

  tft.setTextSize(2);
  tft.setTextColor(color1);
  tft.setCursor(12, 68);
  tft.println(line1);
  tft.setTextColor(color2);
  tft.setCursor(12, 94);
  tft.println(line2);

  tft.setTextSize(1);
  tft.setTextColor(ILI9341_LIGHTGREY);
  tft.setCursor(12, 220);
  tft.print("Tap the screen to skip");
}

void waitForAccess() {
  // This is a presence prompt, not an access-control gate. It can be skipped
  // by touch, on timeout, or on camera failure, and must not be relied on for security.
  Serial.println("\n======= PRESENCE PROMPT =======");

  if (!initCamera()) {
    Serial.println("[PRESENCE] Camera init failed — skipping prompt");
    showAccessScreen("Camera failed", "Skipping...", ILI9341_RED, ILI9341_RED);
    oled.clearDisplay(); oled.setCursor(0, 0);
    oled.println("CAMERA FAIL"); oled.println("Skipping");
    oled.display();
    delay(2000);
    return;
  }
  Serial.println("[PRESENCE] Camera ready.");

  showAccessScreen("Place your HAND", "near the camera", ILI9341_YELLOW, ILI9341_WHITE);

  oled.clearDisplay(); oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println("== PRESENCE ==");
  oled.println("Show your hand");
  oled.println("to the camera");
  oled.println();
  oled.println("Status: waiting...");
  oled.display();

  unsigned long start = millis();
  unsigned long last_oled_update = 0;
  int consecutive_hits = 0;
  int best_pct = 0;
  int frame_pct = 0;
  int last_drawn_pct = -1;
  const int pct_y = 150;
  bool skipped = false;

  while (true) {
    frame_pct = skinPixelPercent();

    if (frame_pct != last_drawn_pct) {
      last_drawn_pct = frame_pct;
      tft.fillRect(12, pct_y, TFT_W - 24, 24, ILI9341_BLACK);
      tft.setTextSize(3);
      tft.setCursor(12, pct_y);
      if (frame_pct < 0) {
        tft.setTextColor(ILI9341_RED);
        tft.print("Capture err");
      } else if (frame_pct >= SKIN_TRIGGER_PCT) {
        tft.setTextColor(ILI9341_GREEN);
        tft.printf("Seen: %d%%", frame_pct);
      } else {
        tft.setTextColor(ILI9341_YELLOW);
        tft.printf("Seen: %d%%", frame_pct);
      }
    }

    if (millis() - last_oled_update > 250) {
      last_oled_update = millis();
      oled.clearDisplay();
      oled.setCursor(0, 0);
      oled.println("== PRESENCE ==");
      oled.println("Skin-tone check");
      oled.println();
      oled.printf("Skin: %d%%\n", frame_pct);
      if (consecutive_hits > 0) {
        oled.printf("Hold: %d/%d\n", consecutive_hits, SKIN_HOLD_FRAMES);
      } else {
        oled.println("Waiting...");
      }
      oled.display();
    }

    int tx, ty;
    if (readTouch(tx, ty)) {
      Serial.println("[PRESENCE] Skipped by touch");
      skipped = true;
      break;
    }

    if (frame_pct >= SKIN_TRIGGER_PCT) {
      consecutive_hits++;
      if (frame_pct > best_pct) best_pct = frame_pct;
      if (consecutive_hits == 1) {
        Serial.printf("[PRESENCE] Object detected (%d%%) — confirming...\n", frame_pct);
      }
      if (consecutive_hits >= SKIN_HOLD_FRAMES) {
        Serial.printf("[PRESENCE] CONFIRMED at %d%%\n", frame_pct);
        break;
      }
    } else {
      if (consecutive_hits > 0) Serial.println("[PRESENCE] Lost — resetting");
      consecutive_hits = 0;
    }

    if (millis() - start > ACCESS_TIMEOUT_MS) {
      Serial.println("[PRESENCE] Timeout — continuing");
      break;
    }

    delay(SKIN_SCAN_INTERVAL);
  }

  tft.fillScreen(ILI9341_BLACK);
  tft.setTextColor(skipped ? ILI9341_YELLOW : ILI9341_GREEN);
  tft.setTextSize(4);
  tft.setCursor(30, 80);
  tft.println(skipped ? "CONTINUING" : "PRESENCE");
  if (!skipped) { tft.setCursor(30, 120); tft.println("DETECTED"); }

  oled.clearDisplay();
  oled.setCursor(0, 0);
  oled.println(skipped ? "== SKIPPED ==" : "== PRESENT ==");
  oled.printf("Match: %d%%\n", best_pct);
  oled.display();

  File f = SD_MMC.open("/access.log", FILE_APPEND);
  if (f) {
    f.printf("%lu %s match=%d%%\n", millis(), skipped ? "SKIPPED" : "PRESENT", best_pct);
    f.close();
  }
  delay(1200);
}

// ============================================================
//  DISPLAYS
// ============================================================
#define TAB_Y    200
#define TAB_H     40
#define HDR_H     26

void drawChrome() {
  tft.fillScreen(ILI9341_BLACK);

  // Header
  tft.fillRect(0, 0, TFT_W, HDR_H, ILI9341_NAVY);
  tft.setTextSize(2);
  tft.setTextColor(ILI9341_WHITE);
  tft.setCursor(8, 5);
  tft.print("CAP COLLECTIVE");
  tft.setTextSize(1);
  tft.setTextColor(WiFi.isConnected() ? ILI9341_GREEN : ILI9341_RED);
  tft.setCursor(236, 5);
  tft.print(WiFi.isConnected() ? "WIFI OK" : "NO WIFI");
  tft.setTextColor(SD_MMC.cardType() != CARD_NONE ? ILI9341_GREEN : ILI9341_ORANGE);
  tft.setCursor(236, 15);
  tft.print(SD_MMC.cardType() != CARD_NONE ? "SD OK" : "NO SD");

  // Language toggle button in header (top-right)
  const LangStrings& L = (currentLang == LANG_HU) ? lang_hu : lang_en;
  tft.fillRect(TFT_W - 50, 0, 50, HDR_H, currentLang == LANG_HU ? ILI9341_RED : ILI9341_BLUE);
  tft.setTextSize(1);
  tft.setTextColor(ILI9341_WHITE);
  tft.setCursor(TFT_W - 44, 8);
  tft.print(currentLang == LANG_HU ? "HU" : "EN");

  // Tab bar - language aware
  const char* names[3] = {L.stats, L.log, L.system};
  const int bw = TFT_W / 3;
  for (int i = 0; i < 3; i++) {
    bool on = (i == tft_view);
    tft.fillRect(i * bw, TAB_Y, bw - 2, TAB_H, on ? ILI9341_CYAN : ILI9341_DARKGREY);
    tft.setTextSize(2);
    tft.setTextColor(on ? ILI9341_BLACK : ILI9341_WHITE);
    int tw = strlen(names[i]) * 12;
    tft.setCursor(i * bw + (bw - tw) / 2, TAB_Y + 12);
    tft.print(names[i]);
  }
}

void drawStatsView() {
  const int y0 = HDR_H + 6;
  const LangStrings& L = (currentLang == LANG_HU) ? lang_hu : lang_en;

  tft.setTextSize(2);
  tft.setTextColor(ILI9341_WHITE);
  tft.setCursor(8, y0);        tft.print("N1");
  tft.setCursor(170, y0);      tft.print("N2");

  tft.setTextSize(5);
  tft.setTextColor(ILI9341_GREEN);
  tft.setCursor(8, y0 + 22);   tft.printf("%lu", (unsigned long)total_by_node[1]);
  tft.setCursor(170, y0 + 22); tft.printf("%lu", (unsigned long)total_by_node[2]);

  tft.setTextSize(2);
  tft.setTextColor(ILI9341_YELLOW);
  tft.setCursor(8, y0 + 70);
  tft.printf("%s %lu", L.total, (unsigned long)(total_by_node[1] + total_by_node[2]));

  // Plastic type bars (NEW)
  tft.setTextSize(1);
  tft.setTextColor(ILI9341_CYAN);
  tft.setCursor(8, y0 + 92);
  tft.print(L.total); tft.print(": "); tft.print((unsigned long)(total_by_node[1] + total_by_node[2]));
  tft.setCursor(180, y0 + 92);
  tft.print("Verified: "); tft.print((unsigned long)(cap_verified_counts[1] + cap_verified_counts[2]));

  // Plastic type breakdown
  uint32_t pmx = 1;
  for (int i = 0; i < 8; i++) if (plastic_counts[i] > pmx) pmx = plastic_counts[i];
  for (int i = 0; i < 8; i++) {
    int y = y0 + 108 + i * 11;
    if (y > TAB_Y - 20) break;  // Don't overflow into tab bar
    tft.setTextSize(1);
    tft.setTextColor(ILI9341_WHITE);
    tft.setCursor(8, y + 2);
    tft.print(PLASTIC_NAMES[i]);
    int len = (int)((plastic_counts[i] * 180UL) / pmx);
    tft.fillRect(72, y, len, 8, ILI9341_CYAN);
    tft.setCursor(72 + len + 4, y + 2);
    tft.printf("%lu", (unsigned long)plastic_counts[i]);
  }

  tft.setTextSize(1);
  tft.setTextColor(ILI9341_LIGHTGREY);
  unsigned long now = millis();
  tft.setCursor(8, TAB_Y - 12);
  tft.printf("%s", L.last_seen);
  tft.setCursor(120, TAB_Y - 12);
  if (last_rx_ms[1]) {
    tft.printf("N1 %lus ago", (now - last_rx_ms[1]) / 1000);
  } else {
    tft.print(currentLang == LANG_HU ? "N1 soha" : "N1 never");
  }
  tft.setCursor(200, TAB_Y - 12);
  if (last_rx_ms[2]) {
    tft.printf("N2 %lus ago", (now - last_rx_ms[2]) / 1000);
  } else {
    tft.print(currentLang == LANG_HU ? "N2 soha" : "N2 never");
  }
}

void drawLogView() {
  tft.setTextSize(1);
  tft.setTextColor(ILI9341_LIGHTGREY);
  tft.setCursor(8, HDR_H + 4);
  tft.printf("Events: %d   (use the arrows to scroll)", event_count);

  const int lines = 9;
  int shown = 0;
  for (int i = 0; i < MAX_EVENTS && shown < lines; i++) {
    int k = i + log_scroll;
    if (k >= event_count || k >= MAX_EVENTS) break;
    int idx = (event_head - 1 - k + MAX_EVENTS * 2) % MAX_EVENTS;
    Event& e = event_buf[idx];
    tft.setTextSize(2);
    tft.setTextColor(COLOR_HUES[e.color_idx < 5 ? e.color_idx : 4]);
    tft.setCursor(8, HDR_H + 18 + shown * 18);
    tft.printf("N%d +%u %-7s %-7s %s %lus",
               e.node_id, e.cap_count,
               COLOR_NAMES[e.color_idx < 5 ? e.color_idx : 4],
               PLASTIC_NAMES[e.plastic_type < 8 ? e.plastic_type : 0],
               e.is_cap ? "CAP" : "---", e.millis_at_rx / 1000);
    shown++;
  }

  // Scroll buttons
  tft.fillRect(TFT_W - 40, HDR_H + 18, 36, 70, ILI9341_DARKGREY);
  tft.fillRect(TFT_W - 40, HDR_H + 96, 36, 70, ILI9341_DARKGREY);
  tft.setTextSize(3);
  tft.setTextColor(ILI9341_WHITE);
  tft.setCursor(TFT_W - 31, HDR_H + 41);  tft.print("^");
  tft.setCursor(TFT_W - 31, HDR_H + 119); tft.print("v");
}

void drawSystemView() {
  const int y0 = HDR_H + 8;
  tft.setTextSize(2);
  tft.setTextColor(ILI9341_WHITE);
  int y = y0;
  tft.setCursor(8, y); tft.printf("WiFi:   %s", WiFi.isConnected() ? "UP" : "DOWN"); y += 20;
  tft.setCursor(8, y); tft.printf("IP:     %s", WiFi.localIP().toString().c_str());   y += 20;
  tft.setCursor(8, y); tft.printf("RSSI:   %d dBm", WiFi.RSSI());                     y += 20;
  tft.setCursor(8, y); tft.printf("Chan:   %d", (int)WiFi.channel());                      y += 20;
  tft.setCursor(8, y); tft.printf("Uptime: %lus", millis() / 1000);                   y += 20;
  tft.setCursor(8, y); tft.printf("Events: %d  Sent: %d", event_count, upload_cursor); y += 20;
  tft.setCursor(8, y); tft.printf("Last HTTP: %d", last_http_code);                   y += 20;
  if (SD_MMC.cardType() != CARD_NONE) {
    uint64_t used = SD_MMC.usedBytes(), total = SD_MMC.totalBytes();
    tft.setCursor(8, y); tft.printf("SD: %.1f/%.0f MB", used / 1048576.0, total / 1048576.0);
  } else {
    tft.setTextColor(ILI9341_RED);
    tft.setCursor(8, y); tft.print("SD: no card");
  }
}

void updateTFT() {
  drawChrome();
  switch (tft_view) {
    case VIEW_STATS:  drawStatsView();  break;
    case VIEW_LOG:    drawLogView();    break;
    case VIEW_SYSTEM: drawSystemView(); break;
  }
  view_dirty = false;
}

// ============================================================
//  WEB SERVER (live data on local network)
// ============================================================
// Serves JSON stats at /stats and an HTML page at / showing live counts.
// Anyone on the same WiFi can open the tower's IP address to view data.

void handleRoot() {
  // Handle language toggle via query param
  if (server.hasArg("lang")) {
    String lang = server.arg("lang");
    if (lang == "hu") { currentLang = LANG_HU; }
    else if (lang == "en") { currentLang = LANG_EN; }
  }
  const LangStrings& L = (currentLang == LANG_HU) ? lang_hu : lang_en;
  unsigned long now = millis();
  unsigned long total = total_by_node[1] + total_by_node[2];
  unsigned long verified = cap_verified_counts[1] + cap_verified_counts[2];

  String html = "<html><head><meta charset='utf-8'><title>Cap Collective Tower — Vision SLM</title>";
  html += "<meta http-equiv='refresh' content='5'>";
  html += "<style>body{font-family:sans-serif;background:#0f172a;color:#e2e8f0;padding:2rem;}"
  "h1{color:#38bdf8;}table{border-collapse:collapse;width:100%;margin-top:1rem;}"
  "th,td{border:1px solid #334155;padding:0.75rem;text-align:left;}"
  "th{background:#1e293b;color:#94a3b8;}"
  ".total{font-size:2rem;font-weight:bold;color:#34d399;}"
  ".verified{font-size:1.2rem;color:#38bdf8;margin-top:0.5rem;}"
  ".lang-switch{margin-top:1rem;}"
  ".lang-switch a{color:#38bdf8;text-decoration:none;margin-right:1rem;}"
  ".lang-switch a.active{text-decoration:underline;}</style></head><body>";
  html += "<h1>CAP COLLECTIVE RADIO TOWER — VISION SLM</h1>";
  html += String("<p>WiFi: ") + String(WiFi.isConnected() ? "UP" : "DOWN") + "  |  IP: " + WiFi.localIP().toString() + "</p>";
  html += String("<div class='total'>") + L.total + ": " + String(total) + "</div>";
  html += String("<div class='verified'>Verified Bottle Caps: " + String(verified) + "</div>");
  html += "<table>";
  html += String("<tr><th>") + L.node + " 1</th><td>" + String(total_by_node[1]) + " (Verified: " + String(cap_verified_counts[1]) + ")</td></tr>";
  html += String("<tr><th>") + L.node + " 2</th><td>" + String(total_by_node[2]) + " (Verified: " + String(cap_verified_counts[2]) + ")</td></tr>";
  html += "</table>";

  html += "<h3>Plastic Types (Vision SLM)</h3><table>";
  for (int i = 0; i < 8; i++) {
    html += "<tr><th>" + String(PLASTIC_NAMES[i]) + "</th><td>" + String(plastic_counts[i]) + "</td></tr>";
  }
  html += "</table>";

  html += String("<h3>") + L.color + "</h3><table>";
  html += "<tr><th>red</th><td>" + String(color_counts[0]) + "</td></tr>";
  html += "<tr><th>blue</th><td>" + String(color_counts[1]) + "</td></tr>";
  html += "<tr><th>green</th><td>" + String(color_counts[2]) + "</td></tr>";
  html += "<tr><th>white</th><td>" + String(color_counts[3]) + "</td></tr>";
  html += "<tr><th>unknown</th><td>" + String(color_counts[4]) + "</td></tr>";
  html += "</table>";

  html += "<div class='lang-switch'>";
  html += "Language: <a href='?lang=en' class='" + String(currentLang == LANG_EN ? "active" : "") + "'>EN</a> / ";
  html += "<a href='?lang=hu' class='" + String(currentLang == LANG_HU ? "active" : "") + "'>HU</a>";
  html += "</div>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

void handleStats() {
  unsigned long total = total_by_node[1] + total_by_node[2];
  unsigned long verified = cap_verified_counts[1] + cap_verified_counts[2];
  String json = "{";
  json += "\"node_1\":"   + String(total_by_node[1]) + ",";
  json += "\"node_2\":"   + String(total_by_node[2]) + ",";
  json += "\"total\":"    + String(total) + ",";
  json += "\"verified_caps\":" + String(verified) + ",";
  json += "\"plastics\":[";
  for (int i = 0; i < 8; i++) {
    json += String(plastic_counts[i]);
    if (i < 7) json += ",";
  }
  json += "],";
  json += "\"colors\":[";
  for (int i = 0; i < 5; i++) {
    json += String(color_counts[i]);
    if (i < 4) json += ",";
  }
  json += "]";
  json += ",\"last_http\":" + String(last_http_code);
  json += ",\"uptime_ms\":" + String(millis());
  json += ",\"wifi_connected\":" + String(WiFi.isConnected() ? "true" : "false");
  json += ",\"ip\":\"" + WiFi.localIP().toString() + "\"";
  json += "}";
  server.send(200, "application/json", json);
}

void updateOLED() {
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0, 0);
  oled.printf("RADIO TOWER  %s\n", WiFi.isConnected() ? "WIFI" : "----");
  oled.printf("N1:%lu N2:%lu\n", (unsigned long)total_by_node[1], (unsigned long)total_by_node[2]);
  oled.printf("Verified:%lu\n", (unsigned long)(cap_verified_counts[1] + cap_verified_counts[2]));
  if (event_count > 0) {
    Event& e = event_buf[(event_head - 1 + MAX_EVENTS) % MAX_EVENTS];
    oled.printf("Last: N%d +%u %s\n", e.node_id, e.cap_count,
                PLASTIC_NAMES[e.plastic_type < 8 ? e.plastic_type : 0]);
    oled.printf("%s %s\n", COLOR_NAMES[e.color_idx < 5 ? e.color_idx : 4],
                e.is_cap ? "CAP" : "REJECT");
  } else {
    oled.println("Waiting for data...");
  }
  oled.printf("Up:%lus SD:%s", millis() / 1000,
              SD_MMC.cardType() == CARD_NONE ? "no" : "ok");
  oled.display();
}

void handleTouch() {
  int x, y;
  if (!readTouch(x, y)) return;
  if (millis() - last_tap_ms < 250) return;     // debounce
  last_tap_ms = millis();
  last_touch_ms = millis();

  // Language toggle button in header (top-right 50x26 area)
  if (x >= TFT_W - 50 && y < HDR_H) {
    currentLang = (currentLang == LANG_HU) ? LANG_EN : LANG_HU;
    view_dirty = true;
    return;
  }

  if (y >= TAB_Y) {
    uint8_t v = constrain(x / (TFT_W / 3), 0, 2);
    if (v != tft_view) { tft_view = v; log_scroll = 0; view_dirty = true; }
    return;
  }
  if (tft_view == VIEW_LOG && x >= TFT_W - 44) {
    if (y < HDR_H + 92) { if (log_scroll > 0) log_scroll--; }
    else                { if (log_scroll < event_count - 1) log_scroll++; }
    view_dirty = true;
  }
}

// ============================================================
//  SD LOGGING
// ============================================================
void logEventToSD(const Event& e) {
  if (SD_MMC.cardType() == CARD_NONE) return;
  File f = SD_MMC.open("/cap_log.csv", FILE_APPEND);
  if (!f) return;
  if (f.size() == 0) f.println("uptime_ms,node_id,caps,color,plastic_type,is_cap");
  f.printf("%lu,%u,%u,%s,%s,%u\n",
           (unsigned long)e.millis_at_rx, e.node_id, e.cap_count,
           COLOR_NAMES[e.color_idx < 5 ? e.color_idx : 4],
           PLASTIC_NAMES[e.plastic_type < 8 ? e.plastic_type : 0],
           e.is_cap);
  f.close();
}

// ============================================================
//  ESP-NOW RECEIVE
// ============================================================
// WiFi task: copy only. Never touch SPI / I2C / SD here.
void onRecv(const esp_now_recv_info_t*, const uint8_t* data, int len) {
  // Accept both legacy (8 bytes) and extended (10 bytes) message formats
  if ((len != sizeof(CapMessage) && len != CAP_MESSAGE_LEGACY_SIZE) || rx_queue == nullptr) return;
  CapMessage m;
  memcpy(&m, data, len);
  // Default new fields for legacy messages
  if (len == CAP_MESSAGE_LEGACY_SIZE) {
    m.plastic_type = 0;  // unknown
    m.is_cap = 1;        // assume cap for legacy
  }
  xQueueSend(rx_queue, &m, 0);     // drop if full: next packet carries the total
}

// loop() context: turn a cumulative packet into an event.
void processPacket(CapMessage m) {
  const uint8_t nid = m.node_id;
  if (nid < 1 || nid > 2) {
    Serial.printf("[RX] unsupported node id %u (kit supports nodes 1-2)\n", nid);
    return;
  }
  if (m.color_idx >= 5) m.color_idx = 4;   // clamp corrupt packet to "unknown"
  if (m.plastic_type >= 8) m.plastic_type = 0;  // clamp

  uint16_t delta;
  if (last_raw[nid] < 0) {
    delta = m.cap_count;                       // never seen this node before
  } else if (m.cap_count >= last_raw[nid]) {
    delta = (uint16_t)(m.cap_count - last_raw[nid]);
  } else if (last_raw[nid] > 60000) {
    delta = (uint16_t)((65535u - last_raw[nid]) + m.cap_count + 1u);   // uint16 wrap
  } else {
    delta = m.cap_count;                       // node rebooted: count since reboot
  }

  if (last_raw[nid] != m.cap_count) raw_dirty = true;
  last_raw[nid]   = m.cap_count;
  last_rx_ms[nid] = millis();

  if (delta == 0) {
    view_dirty = true;                          // heartbeat: liveness only
    return;
  }

  total_by_node[nid] += delta;
  color_counts[m.color_idx] += delta;
  if (m.plastic_type < 8) plastic_counts[m.plastic_type] += delta;
  if (m.is_cap) cap_verified_counts[nid] += delta;

  Event e;
  e.node_id       = nid;
  e.cap_count     = delta;
  e.color_idx     = m.color_idx;
  e.plastic_type  = m.plastic_type;
  e.is_cap        = m.is_cap;
  e.millis_at_rx  = millis();
  e.uploaded      = false;

  event_buf[event_head] = e;
  event_head = (event_head + 1) % MAX_EVENTS;
  event_count++;

  Serial.printf("[RX] Node %u  +%u (raw %u)  %s | Plastic: %s | Cap: %s\n",
                nid, delta, m.cap_count, COLOR_NAMES[m.color_idx],
                PLASTIC_NAMES[m.plastic_type],
                m.is_cap ? "YES" : "NO");

  logEventToSD(e);
  view_dirty = true;
}

void flushRawToFlash() {
  if (!raw_dirty) return;
  prefs.putInt("r1", last_raw[1]);
  prefs.putInt("r2", last_raw[2]);
  raw_dirty = false;
}

// ============================================================
//  WIFI + SUPABASE (PostgREST over HTTPClient, TLS verified)
// ============================================================
void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  WiFi.mode(WIFI_STA);

  // Try primary network first
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("WiFi (primary: Telekom)");
  unsigned long s = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - s < 8000) {
    Serial.print("."); delay(400);
  }
  Serial.println();

  // If primary failed, try fallback network (Iroda hotspot)
  if (WiFi.status() != WL_CONNECTED) {
    Serial.print("WiFi (fallback: Iroda)");
    s = millis();
    WiFi.begin(FALLBACK_WIFI_SSID, FALLBACK_WIFI_PASS);
    while (WiFi.status() != WL_CONNECTED && millis() - s < 8000) {
      Serial.print("."); delay(400);
    }
    Serial.println();
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("WiFi OK  IP=%s  ch=%d\n",
                  WiFi.localIP().toString().c_str(), (int)WiFi.channel());
    esp_wifi_set_ps(WIFI_PS_NONE);
    if (!serverStarted) {
      server.begin();
      server.on("/", handleRoot);
      server.on("/stats", handleStats);
      serverStarted = true;
      Serial.printf(">> Tower IP: %s\n", WiFi.localIP().toString().c_str());
    }
  }
}

void pumpUploads() {
  if (WiFi.status() != WL_CONNECTED) return;

  // Backlog larger than the ring buffer: the oldest events were overwritten.
  if (event_count - upload_cursor > MAX_EVENTS) {
    Serial.printf("[SB] backlog overflow, dropping %d oldest events\n",
                  event_count - upload_cursor - MAX_EVENTS);
    upload_cursor = event_count - MAX_EVENTS;
  }
  if (upload_cursor >= event_count) return;

  int idx = (event_head - (event_count - upload_cursor) + MAX_EVENTS * 2) % MAX_EVENTS;
  Event& e = event_buf[idx];
  if (e.uploaded) { upload_cursor++; return; }

  String json = "{";
  json += "\"node_id\":"   + String(e.node_id)                    + ",";
  json += "\"cap_count\":" + String(e.cap_count)                  + ",";
  json += "\"cap_color\":\"" + String(COLOR_NAMES[e.color_idx < 5 ? e.color_idx : 4]) + "\",";
  json += "\"plastic_type\":\"" + String(PLASTIC_NAMES[e.plastic_type < 8 ? e.plastic_type : 0]) + "\",";
  json += "\"is_cap\":" + String(e.is_cap) + "}";

  int code = 0;
#if SUPABASE_UPLOAD_ENABLED
  WiFiClientSecure client;
  client.useBuiltinCACertBundle();             // verify the Supabase certificate
  HTTPClient http;
  String endpoint = String(SB_URL) + "/rest/v1/cap_counts";
  if (http.begin(client, endpoint)) {
    http.setTimeout(10000);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("apikey", SB_ANON);
    // Legacy anon keys are JWTs and also go in Authorization. New "sb_publishable_"
    // keys are not JWTs and must only be sent in the apikey header.
    if (strncmp(SB_ANON, "eyJ", 3) == 0) {
      http.addHeader("Authorization", String("Bearer ") + SB_ANON);
    }
    http.addHeader("x-device-key", DEVICE_KEY);   // the anon key alone cannot insert
    http.addHeader("Prefer", "return=minimal");
    code = http.POST(json);
    http.end();
  } else {
    code = -100;
  }
#else
  code = 204;                                   // upload disabled: log locally only
#endif
  last_http_code = code;

  if (code >= 200 && code < 300) {
    e.uploaded = true;
    upload_cursor++;
    Serial.printf("[SB] OK  %s\n", json.c_str());
  } else {
    Serial.printf("[SB] ERR %d  %s\n", code, json.c_str());
  }
}

// ============================================================
//  SETUP / LOOP
// ============================================================
void setup() {
  Serial.begin(115200); delay(500);
  Serial.println("\n=== RADIO TOWER ===");

  Wire.begin(OLED_SDA, OLED_SCL);
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.clearDisplay(); oled.setTextSize(1); oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0,0); oled.println("Booting..."); oled.display();

  SPI.begin(TFT_SCK, TOUCH_MISO, TFT_MOSI, -1);
  tft.begin(16000000);   // 16 MHz: reliable over jumper wires (40 MHz needs short PCB traces)
  tft.setRotation(1);
  tft.fillScreen(ILI9341_BLACK);
  ts.begin(SPI);
  ts.setRotation(1);

  prefs.begin("tower", false);
  last_raw[1] = prefs.getInt("r1", -1);
  last_raw[2] = prefs.getInt("r2", -1);
  rx_queue = xQueueCreate(RX_QUEUE_LEN, sizeof(CapMessage));

  SD_MMC.setPins(39, 38, 40);
  if (SD_MMC.begin("/sdcard", true)) {
    Serial.printf("SD OK  %llu MB total\n",
                  SD_MMC.totalBytes() / (1024ULL * 1024ULL));
  } else {
    Serial.println("SD FAIL (tower will run without SD logging)");
  }

  connectWiFi();
  Serial.printf("\n>> Tower MAC: %s\n", WiFi.macAddress().c_str());
  Serial.printf(">> Tower CH:  %d   <-- must equal SECRET_RADIO_CHANNEL on both counters\n\n",
                (int)WiFi.channel());

  if (WiFi.status() == WL_CONNECTED && !serverStarted) {
    Serial.printf(">> Tower IP: %s\n\n", WiFi.localIP().toString().c_str());
    server.begin();
    server.on("/", handleRoot);
    server.on("/stats", handleStats);
    serverStarted = true;
  }

  int ch = WiFi.channel();
  esp_err_t err = esp_wifi_set_channel(ch, WIFI_SECOND_CHAN_NONE);
  if (err == ESP_OK) Serial.printf("Tower radio locked to channel %d\n", ch);

  if (esp_now_init() == ESP_OK) {
    esp_now_register_recv_cb(onRecv);
    esp_wifi_set_ps(WIFI_PS_NONE);
    Serial.println("ESP-NOW receiver ready");
  } else {
    Serial.println("ESP-NOW FAIL");
  }

  waitForAccess();

  view_dirty = true;
  updateTFT();
  updateOLED();
  last_rotate_ms = millis();
}

void loop() {
  CapMessage m;
  while (xQueueReceive(rx_queue, &m, 0) == pdTRUE) processPacket(m);

  handleTouch();

  // Tabs rotate on their own until somebody touches the screen.
  if (millis() - last_touch_ms > TOUCH_HOLD_OFF_MS &&
      millis() - last_rotate_ms > AUTO_ROTATE_MS) {
    last_rotate_ms = millis();
    tft_view = (tft_view + 1) % 3;
    view_dirty = true;
  }

  static unsigned long last_refresh = 0;
  if (view_dirty || millis() - last_refresh > 3000) {
    last_refresh = millis();
    updateTFT();
    updateOLED();
  }

  static unsigned long last_upload = 0;
  if (millis() - last_upload > 1500) {
    last_upload = millis();
    pumpUploads();
  }

  static unsigned long last_flush = 0;
  if (millis() - last_flush > 10000) {
    last_flush = millis();
    flushRawToFlash();
  }

  server.handleClient();  // keep web server alive for live data viewing

  if (WiFi.status() != WL_CONNECTED) {
    static unsigned long last_retry = 0;
    if (millis() - last_retry > 10000) {
      last_retry = millis();
      connectWiFi();
    }
  }

  delay(20);
}
