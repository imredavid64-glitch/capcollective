// ============================================================
// Cap Collective — Coaster Heat-Press Frame (laser-cut)
// ------------------------------------------------------------
// A 2x2 frame that molds 4 round coasters per press cycle.
// Export: Top view (numpad 7) -> File -> Export -> Export as DXF
// Units: millimeters
//
// MATERIAL WARNING: this frame sits in a heat press at about 140 C. Do NOT cut it
// from acrylic or plywood (acrylic softens near 100 C; wood chars). Use a metal
// plate (for example aluminum) cut by waterjet, CNC or a fabricator, and have your
// safety lead approve the design before students use it with heat.
// ============================================================

SHOW_LABELS = false;

// ---- Parameters (EDIT THESE) ----
coaster_d = 90;    // coaster diameter
wall      = 12;    // frame border width AND web between coasters
// outer frame size (square) is derived: 2 coasters + 3 walls
frame     = 2*coaster_d + 3*wall;
handle_w  = 25;    // side handle width (for lift-out)

// ---- Derived ----
module coaster_hole(cx, cy) {
    translate([cx, cy]) circle(d = coaster_d);
}

module screws(cx, cy, size) {
    // clamp screw holes in the four corners of the frame
    for (x = [cx - size/2 + wall/2, cx + size/2 - wall/2])
        for (y = [cy - size/2 + wall/2, cy + size/2 - wall/2])
            translate([x, y]) circle(d = 4);
}

// 2x2 grid centers
c1 = wall + coaster_d/2;
c2 = wall + coaster_d + wall + coaster_d/2;

difference() {
    union() {
        // main frame
        square([frame, frame]);
        // side handles (optional lift tabs)
        translate([-handle_w, frame/2 - 20]) square([handle_w, 40]);
        translate([frame, frame/2 - 20])    square([handle_w, 40]);
    }
    // coaster cavities
    coaster_hole(c1, c1);
    coaster_hole(c2, c1);
    coaster_hole(c1, c2);
    coaster_hole(c2, c2);
    // clamp screw holes
    screws(frame/2, frame/2, frame);
}

// ---- Reference: single coaster outline (cut separately) ----
if (SHOW_LABELS) {
    translate([frame + handle_w + 30, 0]) circle(d = coaster_d);
    translate([0, -20]) text("Cap Collective — Coaster Press Frame", size = 9);
    translate([0, -32]) text("Cavity for HDPE sheet; press 140C x5min + flip x5min", size = 7);
}
