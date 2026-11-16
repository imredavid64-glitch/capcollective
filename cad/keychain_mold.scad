// ============================================================
// Cap Collective — Keychain Mold, FORM-AND-FIT PROTOTYPE (3D print / CNC)
// ------------------------------------------------------------
// Two-part mold for a round keychain with a keyring lug (single polymer).
// Render (F6) -> File -> Export -> Export as STL
// Units: millimeters
//
// HOW IT CLOSES: print/cut both halves, then flip the right-hand half over
// ABOUT THE X AXIS (the long axis of the block) and set it on the left half.
// Everything that must meet (gate, vent, keyring core pin and its socket,
// alignment pins and holes) sits on the X axis or is symmetric about it.
//
// MATERIAL WARNING: a 3D-printed (PETG/ASA/PLA) mold CANNOT take molten HDPE
// or PP: it will soften and deform at the temperatures used for injection.
// Use the printed version only to check shape and fit (for example with
// silicone, clay or a room-temperature resin trial). For real HDPE/PP
// injection, have the same geometry machined in aluminum (see the Center tier
// "Precision Aluminum Molds" line) and get your safety lead's approval first.
// ============================================================

$fn = 64;

// ---- Parameters (EDIT THESE) ----
blk_x    = 90;
blk_y    = 60;
blk_z    = 18;    // block thickness (each half)

cav_d    = 40;    // keychain cavity diameter
cav_deep = 5;     // cavity depth per half  (total product ~10mm)
hole_d   = 4;     // keyring hole through the lug
lug_d    = hole_d + 8;       // lug that carries the keyring hole
lug_x    = cav_d/2 + 2;      // lug centre on the +X axis (overlaps the disc)

pin_d    = 6;     // alignment pin diameter
pin_h    = 8;     // alignment pin height
pin_inset = 8;    // pin inset from block corner

sprue_d  = 5;     // injection gate diameter (at the -X end)
vent_w   = 4;     // vent width
vent_deep = 0.3;  // vent depth (shallow so air escapes but plastic does not)

core_slack  = 0.2;   // pin stops this far short of the socket floor
socket_deep = 1.5;   // socket depth in the mating half

// ---- One mold half ----
module half(with_pins) {
    floor_z = blk_z/2 - cav_deep;        // cavity floor height in this half
    difference() {
        cube([blk_x, blk_y, blk_z], center = true);

        // keychain cavity: round body + keyring lug
        translate([0, 0, blk_z/2 - cav_deep/2]) {
            cylinder(h = cav_deep + 0.02, d = cav_d, center = true);
            translate([lug_x, 0, 0])
                cylinder(h = cav_deep + 0.02, d = lug_d, center = true);
        }

        // gate: runs along the X axis from the -X block edge into the cavity
        L = blk_x/2 - cav_d/2 + 2;
        translate([-(blk_x/2 + 1) + L/2, 0, blk_z/2 - 2]) rotate([0, 90, 0])
            cylinder(h = L, d = sprue_d, center = true);

        // vent: shallow slot from the lug edge out to the +X block edge
        // (the lug is the last part to fill, so the air escapes here)
        vx0 = lug_x + lug_d/2 - 0.5;
        vx1 = blk_x/2 + 1;
        translate([(vx0 + vx1)/2, 0, blk_z/2 - vent_deep/2])
            cube([vx1 - vx0, vent_w, vent_deep + 0.02], center = true);

        // socket that receives the keyring core pin (half without the pin)
        if (!with_pins)
            translate([lug_x, 0, floor_z - socket_deep/2 + 0.01])
                cylinder(h = socket_deep + 0.02, d = hole_d + 0.4, center = true);

        // alignment pin HOLES (in the half without pins)
        if (!with_pins)
            for (x = [-blk_x/2 + pin_inset, blk_x/2 - pin_inset])
                for (y = [-blk_y/2 + pin_inset, blk_y/2 - pin_inset])
                    translate([x, y, 0])
                        cylinder(h = blk_z + 2, d = pin_d, center = true);
    }

    if (with_pins) {
        // alignment PINS (on the pin half)
        for (x = [-blk_x/2 + pin_inset, blk_x/2 - pin_inset])
            for (y = [-blk_y/2 + pin_inset, blk_y/2 - pin_inset])
                translate([x, y, blk_z/2])
                    cylinder(h = pin_h, d = pin_d);

        // keyring CORE PIN: stands in the lug, spans the whole product
        // thickness (2 x cav_deep) and seats in the mating half's socket
        translate([lug_x, 0, floor_z])
            cylinder(h = 2*cav_deep + socket_deep - core_slack, d = hole_d);
    }
}

// ---- Lay out both halves side by side for printing ----
translate([-blk_x/2 - 5, 0, blk_z/2]) half(true);    // pin half
translate([ blk_x/2 + 5, 0, blk_z/2]) half(false);   // socket half (flip over X axis to close)

// ---- Notes ----
// The printed version is a fit check only (see MATERIAL WARNING above).
// Apply release agent to the cavity before any trial.
// Mono-material: use HDPE or PP flakes only, so the product can be re-shredded.
