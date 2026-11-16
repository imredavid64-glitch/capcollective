## Cap Collective v1.1.0 — Cleanup & Finalization

This release makes the kit safe to publish and honest about what it does. There
is no new curriculum content; every change below fixes a release blocker or a
misleading claim.

### What Changed

**Security**
- Scrubbed the real WiFi SSID and Supabase anon key from git history. Firmware
  reads credentials from the gitignored `secrets.h`; no real credentials remain
  in any commit.
- Removed the non-working `@capcollective.org` addresses and the dead Sponsor
  configuration.

**Dashboard**
- Added a `dataSource` field and an explicit **demo-data banner**; the dashboard
  no longer claims "Live Data Active" when it is showing sample data.
- Added real `/impact`, `/products`, `/students`, `/collection`, `/settings`,
  and `/get-started` pages.
- Replaced every dead internal route and fake social/repo link with working
  docs-site, GitHub, or Discord links.
- Softened unverified reach claims and removed the unsupported WCAG 2.1 AA
  claim.

**Firmware**
- Radio Tower now converts cumulative node totals into per-event deltas and
  ignores zero-delta heartbeats, fixing double-counted caps.
- Reworded the camera "access gate" as a presence heuristic. It is not face
  recognition or a security control, and the docs now say so.

**Kit / Release**
- Regenerated both print-ready PDFs from the current markdown sources.
- Added `generate_pdfs.py`, `csv/README.md`, and a docs-sync drift check in CI.
- Release assets now include PDFs, CSV, CAD, firmware source, and a dashboard
  zip (instead of trying to upload a directory).

### What's Included
- **35 numbered guides** (plus a 60-minute `START_HERE.md`) covering curriculum, safety, operations, business, privacy, and scaling
- **4 PowerPoint presentations** (Launch Deck, Teacher PD Workshop, Launch Week Run-of-Show, Grant Pitch Deck)
- **Importable CSV templates** for the Command Center workbook
- **Parametric CAD** for a collection box, coaster press frame, and keychain
  mold, plus ready-to-cut DXF and ready-to-slice STL exports
- **3 ESP32 firmware projects** (Node 1, Node 2, Radio Tower)
- **Next.js dashboard** with a bundled demo mode and CSV/Sheets data adapter
- **MkDocs documentation site** source

### Quick Start
1. Read [README.md](https://github.com/imredavid64-glitch/capcollective/blob/master/README.md)
2. Follow the [Quick Start Guide](https://imredavid64-glitch.github.io/capcollective/getting-started/quick-start/)
3. Join the [Discord community](https://discord.gg/MpYwN3Kyg)

### Requirements
- Budget: $500–$10,000+ (3 tiers)
- Space: 200+ sq ft, ventilation, 16A power
- Students: Grades 3–12 (K-2 with teacher assistance)
- Time: 18-week (one semester) implementation program

MIT License | https://github.com/imredavid64-glitch/capcollective
