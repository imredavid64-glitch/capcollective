# Cap Collective — Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

---

## [Unreleased]

### Licensing
- Split into three licenses: MIT for code, CC BY-SA 4.0 for content, CERN-OHL-S v2 for hardware. `LICENSE` is now an index.
- README, MkDocs license page, dashboard footer, firmware docs and PDF cover text updated to match.

### Maintainer documents
- Added `BUSINESS_MODEL.md`, `SURVEY_QUESTIONS_EN.md` and `SURVEY_QUESTIONS_HU.md` (not part of the school kit or PDFs).
- Removed unverified compliance claims, recomputed the cost and cash-flow tables, and marked planned files as planned.
- Linked them from the README, `sync_docs.py` and the MkDocs nav.

### Docs
- Refreshed `33_REMAINING_GAPS_AND_TECHNICAL_DEBT.md` with this pass and the open items.

---

## [1.1.1] - 2026-11-16 - School-readiness review

Fixes from a school-adoption review (safety, privacy, legal, accuracy). Nothing here
makes the kit professionally reviewed: the safety procedures, forms and privacy guidance
are still drafts that need your own safety, legal, insurance and IT sign-off.

### ⚠️ Action needed if you already deployed the firmware or database
- **Supabase:** re-run `supabase_schema.sql`. It removes the old public-read policies on
  student, sales and collection tables and adds a device-key insert policy. Set your own
  device key in the policy first (the script stops if you forget).
- **Radio Tower:** add `#define SECRET_DEVICE_KEY "..."` to your local `secrets.h`
  (same value as in the Supabase policy) and re-flash.

### 🔒 Privacy and security
- Public leaderboard is anonymous by default; names need `SHOW_STUDENT_NAMES=true`.
- Supabase: public read only on `cap_counts` and `impact_metrics`; inserts need a device key.
- Removed unsupported compliance claims (FERPA/COPPA/GDPR, signed DPA, encrypted ESP-NOW,
  locked bootloader) from `SECURITY.md`; the docs page now syncs from it.
- New `34_DATA_PRIVACY_AND_STUDENT_DATA_GUIDE.md`; forms 18 to 20 (emergency treatment,
  off-site, camera notice); Form 15 corrected; student codes in templates.

### 🦺 Safety content
- Added "draft, not professionally reviewed" notices and `[PENDING REVIEW]` markers.
- Removed the incorrect "do not use water on plastic fires" and "N95 as vapor protection"
  statements; replaced paper-shredder recommendations with plastic-rated shredders or
  bought-in flake; reconciled supervision ratios; PET marked as outside the 200 C limit.

### 🧰 CAD
- Keychain mold: added the keyring core pin and socket, fixed the vent; printed version is a
  fit check only. Collection box panels now close. Coaster frame border fixed; metal required.
  DXF/STL re-exported with OpenSCAD 2021.01.

### 📣 Claims and accuracy
- Removed invented "pilot schools" results; unified impact targets as planning targets.
- Corrected NGSS descriptions, CO2e attribution, km/miles, license page, and deck formatting.
- Added `START_HERE.md` (60-minute path and go/no-go list); school PDF excludes maintainer
  documents 00 and 33.

---

## [1.1.0] - 2026-11-09

Cleanup and finalization release. No new curriculum content; this pass makes the
repository honest, safe to publish, and reproducible.

### 🔒 Security
- Removed the real WiFi SSID and Supabase anon key from **git history** by
  rewriting the three commits that contained them. Firmware already read
  credentials from the gitignored `secrets.h`; the history no longer exposes
  them.
- Replaced every non-working `@capcollective.org` address with a working
  contact and removed the dead Sponsor/FUNDING configuration.

### 🐛 Fixed
- Radio Tower no longer double-counts caps: Node 2 heartbeat packets (delta 0)
  are ignored, and cumulative totals are converted to per-event deltas with
  wrap/reboot handling.
- Reworded the Radio Tower camera "access gate" as a **presence heuristic**.
  It is not face recognition, biometric ID, or a security control, and the docs
  now say so.
- Dashboard no longer claims "Live Data Active" when it is showing bundled
  sample data. `DashboardData` now carries `dataSource: 'live' | 'demo'` and the
  UI shows an explicit demo banner.
- Added real dashboard pages: `/impact`, `/products`, `/students`,
  `/collection`, `/settings`, and `/get-started`.
- Replaced every dead internal dashboard route and fake external account
  (`github.com/capcollective`, `discord.gg/capcollective`, `twitter.com/...`)
  with working docs-site, GitHub, or Discord links.
- README index collision: `FIRMWARE_AND_IOT_GUIDE.md` is no longer numbered 33;
  `33_REMAINING_GAPS_AND_TECHNICAL_DEBT.md` is listed.
- README no longer advertises external dashboard URLs that serve unrelated
  projects. It now documents self-hosting the included dashboard.
- CI release job zips `cap-collective-dashboard/` instead of trying to upload a
  directory as a release asset.
- Softened unverified reach claims ("10+ schools", "50+ teachers") and removed
  the unsupported "WCAG 2.1 AA" claim.

### 🚀 Improved
- Added `generate_pdfs.py` so the print-ready PDFs can be rebuilt from the
  current markdown sources (Chrome/Edge headless).
- Regenerated `pdf/CapCollective_Implementation_Kit.pdf` and
  `pdf/CapCollective_Overview.pdf` from the current sources.
- Exported the parametric CAD to production files: `collection_box.dxf`,
  `coaster_press_frame.dxf`, and `keychain_mold.stl`.
- Added `csv/README.md` labeling every CSV as ready-to-import sample data.
- Added a docs-sync drift check to CI.
- Release assets now include PDFs, CSV, CAD, firmware source, and a dashboard
  zip.

---

## [1.0.1] - 2026-10-30

### 🐛 Fixed
- Restored five documentation pages that the sync script had overwritten with
  empty extractions: Budget Tiers, 5-Step Process, Grade Bands, Operations
  Playbook, and FAQ
- `sync_docs.py` now refuses to replace a substantial page with a short or
  failed extraction
- README emoji/arrows were double-encoded; restored proper UTF-8
- Stale `discord.gg/capcollective` invites replaced with the real
  `discord.gg/MpYwN3Kyg` in the README and docs site
- `mkdocs.yml` `site_url` now points at the live GitHub Pages URL (correct
  canonical links and sitemap)

### 🚀 Improved
- Added **Visual Implementation Tracker** page to the docs site
- Added `requirements-docs.txt` and pinned the docs workflow to it
- Documented print-ready PDFs in the README kit contents
- Release assets now include PDFs plus CSV, CAD, and firmware zips
- Every CSV in `csv/` is now genuinely importable: formula cells containing
  commas or quotes are properly quoted, so each file parses to its header width
- Budget and Impact tabs ship single-table files (`07a`/`07b`/`07c`, `05b`); the
  combined five-section budget workbook moved to `csv/reference/`

### 🔧 Dashboard / Deployment
- Fixed `vercel.json`: removed the static `out` output directory (the app is a
  Next.js build), removed the legacy `@sheets_id` secret reference, and switched
  the cron to a daily schedule compatible with the Vercel Hobby plan
- Documented the correct Vercel production setup (root directory, production
  branch, environment variables)

---

## [1.0.0] - 2024-10-18

### 🚀 Features
- Complete Cap Collective School Implementation Kit v1.0
- 33 comprehensive markdown documents covering all aspects of the program
- Launch Deck (30 slides) with three audience tracks (K-5, 6-8, 9-12)
- Teacher Implementation Guide (8 chapters, ~50 pages equivalent)
- Command Center Google Sheets (8 tabs with auto-formulas)
- Safety SOPs & Risk Assessment for all machines
- 12 Full Lesson Plans across 4 grade bands (K-2, 3-5, 6-8, 9-12)
- Student Role Cards & Scheduling (7 rotating roles)
- Grant & Fundraising Templates (4 grants + 5 outreach scripts)
- Procurement, Payment & Finance Playbook
- Equipment & CAD Index with parametric OpenSCAD designs
- Printable Resources (posters, signs, log sheets, badges)
- Certification & Training Pack with quizzes and certificates
- Launch Week & Communications Kit (run-of-show + templates)
- Eco-Store Operations Manual
- Impact Reporting Templates (monthly/semester/annual)
- Engagement & Gamification Guide
- Accessibility & Inclusion Guide
- District Scale & Replication Guide
- Continuity & Handover Guide
- Data Science & AI Extension Guide
- IoT & Live Tracking Guide
- Supplier & Partner Directory
- Train-the-Trainer & Ambassador Program
- Digital Products & Online Store Guide

### 🔧 Hardware / CAD
- Parametric Collection Box (laser-cut flat panels, DXF export)
- Coaster Heat-Press Frame (2x2 cavity, 90mm coasters)
- Keychain Mold (injection molding ready)
- All CAD in OpenSCAD (.scad) with configurable parameters

### 💻 Firmware / IoT
- Node 1: ESP32-S3 CAM + Ultrasonic + Color Detection → ESP-NOW
- Node 2: ESP32 + IR Beam-Break / Ultrasonic → ESP-NOW
- Radio Tower: ESP32-S3 + TFT + OLED + SD + Camera → WiFi → Supabase
- ESP-NOW mesh communication (2.4 GHz, channel configurable)
- Camera-based access control (skin detection) for Radio Tower
- SD card logging (CSV) + Supabase real-time sync
- PlatformIO configuration for all nodes

### 🌐 Dashboard / Software
- Next.js 14 + TypeScript + Tailwind CSS dashboard
- React components: StatCard, CollectionChart, ProductMixChart, Leaderboard, SensorStatus
- Recharts visualizations
- Supabase PostgreSQL backend with realtime subscriptions
- Vercel/Netlify deployment ready
- Docker multi-stage build support

### 📊 Spreadsheets / Data
- 6 Importable CSV templates for Command Center tabs
- Collection Tracker, Equipment Procurement, Student Roles, Product Inventory, Impact Dashboard, Sensor Data Log
- All formulas and conditional formatting documented

### 📚 Documentation
- Comprehensive README with quick-start guides for all audiences
- Master Plan document with Google API integration plan
- Program Overview with grade-band differentiation
- Implementation Readiness Audit
- Firmware & IoT Integration Guide
- Website & Dashboard Deployment Guide

### 🔒 Security
- SECURITY.md with vulnerability reporting process
- Student data privacy considerations (FERPA, COPPA, GDPR)
- IoT device security model (local ESP-NOW, single WiFi gateway)
- Supabase Row Level Security policies

### ♻️ Refactoring / Maintenance
- Organized file structure with numbered prefixes for teaching sequence
- Consistent markdown formatting across all documents
- CSV files in dedicated `csv/` directory
- CAD files in dedicated `cad/` directory
- Firmware organized by node in `firmware/` directory
- Dashboard in `cap-collective-dashboard/` with full Next.js structure

### 🧪 Tests
- GitHub Actions CI pipeline with:
  - Markdown linting (markdownlint)
  - Link checking (markdown-link-check)
  - Spell checking (cspell)
  - Dashboard build + lint + typecheck
  - Firmware compile check (PlatformIO)
  - CAD syntax validation (OpenSCAD)
  - CSV structure validation

### 📦 Open Source Infrastructure
- MIT License
- CONTRIBUTING.md with detailed guidelines
- CODE_OF_CONDUCT.md (Contributor Covenant v2.1)
- GitHub Issue Templates (bug, feature, documentation)
- Pull Request Template
- GitHub Actions CI/CD workflow
- Dependabot configuration
- GitHub Sponsors / FUNDING.yml
- Release automation with changelog generation

---

## [Unreleased]

### Planned for v1.2.0
- [ ] Spanish translation of core documents
- [ ] French translation of core documents
- [ ] Mobile app for data collection (React Native / Expo)
- [ ] Additional CAD designs: plant pot mold, tile mold, filament extruder
- [ ] Advanced dashboard: predictive analytics, ML-based collection forecasting
- [ ] Automated Google Slides/Docs/Sheets creation via API
- [ ] Teacher PD video library (substitute-ready)
- [ ] District admin dashboard (multi-school view)
- [ ] Integration with Google Classroom / Canvas LMS
- [ ] Accessibility audit of dashboard against WCAG 2.1 AA

### Planned for v1.3.0
- [ ] Multi-language firmware menus
- [ ] Solar-powered collection box variant
- [ ] Micro:bit version for younger grades (no soldering)
- [ ] Curriculum mappings for additional national standards (UK, AU, CA, EU)
- [ ] Grant template library expansion (EU Horizon, NSF, local foundations)
- [ ] Corporate partnership CRM template
- [ ] Student portfolio export (for college applications)

---

## Version History

| Version | Date | Description |
|---------|------|-------------|
| 1.1.0 | 2026-11-09 | Cleanup: credential history scrub, honest dashboard, firmware fix, regenerated PDFs |
| 1.0.1 | 2026-10-30 | Documentation and CSV import fixes |
| 1.0.0 | 2024-10-18 | Initial release - Complete School Implementation Kit |

---

## Release Process

1. Update version in `package.json` (dashboard) and tag: `git tag v1.x.x`
2. GitHub Actions automatically:
   - Runs full CI pipeline
   - Generates CHANGELOG from commits
   - Creates GitHub Release with assets
   - Deploys dashboard preview
3. Manual: Announce on Discord, update website, email newsletter

---

*For older changes, see git history: `git log --oneline --all`*
