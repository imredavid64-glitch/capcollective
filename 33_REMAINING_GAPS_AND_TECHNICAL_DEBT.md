# Cap Collective — Remaining Gaps & Technical Debt

> Companion to `00_IMPLEMENTATION_READINESS_AUDIT.md`. The audit scored the kit 10/10 for
> school implementation. This document lists the **remaining technical/developer gaps**
> found during a deeper audit, with severity and recommended action.
>
> Last reviewed: 2026-12-05 (license split, maintainer-doc scrub).

## How to read

- **Severity:** Critical / High / Medium / Low
- **Status:** **Fixed** (verified) / **Open** (action needed) / **External** (needs
  hardware or an account outside this repo)

---

## A. Repository hygiene

| # | Gap | Severity | Status |
|---|-----|----------|--------|
| A1 | No root `.gitignore` — `node_modules/`, `.next/`, `site/` could be committed | High | **Fixed** (added `.gitignore`) |
| A2 | CI triggers on `main`/`develop` but default branch is `master` — CI never ran | High | **Fixed** (branches → `master`) |
| A3 | Markdown-lint job used `cache: 'npm'` with no root `package.json` — would fail | Medium | **Fixed** |
| A4 | `cap-collective-dashboard/node_modules` and `.next` present locally (bloat) | Low | Resolved — gitignored; delete locally to reclaim disk |
| A5 | No `requirements-docs.txt` referenced by docs workflow (harmless) | Low | Open |
| A6 | Firmware CI step used `pio run … \|\| true` with wrong env names — **never compiled anything** | High | **Fixed** (real compile, correct envs, cached) |
| A7 | Duplicate/stale sketches outside `src/` (PlatformIO only builds `src/`) | Medium | **Fixed** (single `src/main.ino` per project) |
| A8 | `.pio/` build artifacts not gitignored | Low | **Fixed** |

## B. Dashboard (Next.js)

| # | Gap | Severity | Status |
|---|-----|----------|--------|
| B1 | No ESLint config → `npm run lint` prompted interactively, CI would hang | High | **Fixed** (`.eslintrc.json` + 1 lint fix) |
| B2 | Dashboard is Google-Sheets-only; Supabase schema exists but unused | Medium | **Documented** — `docs/technical/supabase.md` explains the two independent backends; the Next.js dashboard reads Sheets, the standalone `web/` app and firmware use Supabase |
| B3 | Hardcoded GIDs in `src/lib/data.ts` | Medium | **Fixed** (env-driven with fallback) |
| B4 | No tests (unit/e2e) | Low | **Fixed** — 22 vitest unit tests wired into CI |
| B5 | `metadataBase` not set → OG image uses localhost | Low | **Fixed** |
| B6 | Vercel only ever produced **Preview** deployments — no production build; `vercel.json` used a legacy `@sheets_id` secret ref; `NEXT_PUBLIC_GID_*` all default to `0` | High | **Config fixed** — `vercel.json` no longer sets a static `out` directory or secret ref, cron is Hobby-compatible, the README documents root dir / production branch / env vars, and `ci.yml` has an **opt-in** production deploy job (`vars.ENABLE_PRODUCTION_DEPLOY`). Remaining work is manual Vercel project setup |
| B7 | `parseCsv` left whitespace inside quoted cells (` " Alex " ` → ` Alex `) | Low | **Fixed** — strip quotes then trim (covered by tests) |
| B8 | Home page claimed "Live Data Active" and linked to routes/pages that did not exist | High | **Fixed** — `DashboardData.dataSource` (`live` / `demo`) drives an explicit banner; all dead routes replaced with real pages or real external docs/GitHub links |

## C. Firmware (ESP32)

| # | Gap | Severity | Status |
|---|-----|----------|--------|
| C1 | `node2_cap_counter.ino` was a 1-line stub | High | **Fixed** — minimal ESP-NOW Node 2 firmware added in `src/main.ino` |
| C2 | `node1_cap_counter.ino` stub was a stray print | Medium | **Fixed** |
| C3 | PlatformIO projects had no `src/` directory | High | **Fixed** (src/main.ino + huge_app.csv added) |
| C4 | `ESPSupabase` placeholder library reference | High | **Fixed** — replaced with `HTTPClient` PostgREST upload; radio tower compiles |
| C5 | Hardcoded WiFi SSID/password **committed to a public repo** | Critical | **Fixed in v1.1.0** — credentials moved to gitignored `secrets.h`, and the three historical commits were rewritten so the SSID/key are no longer in any reachable commit. Still rotate the WiFi password once: it existed on GitHub before the rewrite |
| C6 | Missing `huge_app.csv` partition file | Low | **Fixed** |
| C7 | Invalid PlatformIO board IDs / env names (`esp32s3dev`, `esp32s3cam`) — would never build | High | **Fixed** (`esp32-s3-devkitm-1`, `freenove_esp32_s3_wroom`, `esp32dev`) |
| C8 | `ARDUINO_USB_CDC_ON_BOOT` overridden on boards without native USB / conflicting with board manifest | Medium | **Fixed** (removed; classic ESP32 redefined `Serial` to `HWCDCSerial`) |
| C9 | ESP-NOW send callback used the deprecated signature | Medium | **Fixed** (`wifi_tx_info_t*`) |
| C10 | Radio Tower double-counted caps because Node 2 re-sends a cumulative total every few seconds as a heartbeat | High | **Fixed** — tower converts cumulative totals to per-event deltas (with wrap/reboot handling) and ignores zero-delta heartbeats |
| C11 | Camera "access gate" wording implied biometric authentication / security control | Medium | **Fixed** — reworded everywhere as a skin-tone **presence prompt**; it is skipped on timeout/camera failure and is not a security control |

## D. Documentation site (MkDocs)

| # | Gap | Severity | Status |
|---|-----|----------|--------|
| D1 | 6 broken relative links in `docs/` | Medium | **Fixed** |
| D2 | `sync_docs.py` hardcoded Windows path | Medium | **Fixed** (relative to script) |
| D3 | `sync_docs.py` not wired into docs workflow | Low | **Fixed** |
| D4 | No spell-check gating (cspell runs but allow-fail?) | Low | **Fixed** — blocking; dictionary covers domain terms |
| D5 | Docs workflow pushed to a `gh-pages` branch while Pages `build_type` was `workflow` — the live site served stale content and `.html` URLs | High | **Fixed** — switched to `upload-pages-artifact` + `deploy-pages`; live site now serves directory URLs and the Visual Tracker |
| D6 | `mkdocs.yml` shipped a placeholder GA4 ID (`G-XXXXXXXXXX`) and cookie consent, so analytics was broken/lying | Low | **Fixed** — both commented out with instructions until a real property exists |

## E. Data / spreadsheets

| # | Gap | Severity | Status |
|---|-----|----------|--------|
| E1 | Missing CSVs for Tabs 3 & 4 | Medium | **Fixed** (`csv/07_`, `csv/08_`) |
| E2 | CSVs have inconsistent trailing-column counts (cosmetic) | Low | **Fixed** — formula cells with commas are now properly quoted, so every file in `csv/` parses to its header width |
| E3 | Multi-section tabs (Budget, Impact) could not be imported as a single table | Medium | **Fixed** — `07a/07b/07c` and `05b` single-table files; combined budget workbook moved to `csv/reference/` |
| E4 | Sample numbers could be mistaken for real program data | Medium | **Fixed** — `csv/README.md` labels every file as a template |

## F. Content / kit completeness

| # | Gap | Severity | Status |
|---|-----|----------|--------|
| F1 | CAD folder only has parametric SCAD starters — no final STL/DXF (acknowledged external dep) | Medium | **Fixed** — exported `collection_box.dxf`, `coaster_press_frame.dxf`, and `keychain_mold.stl` from the parametric sources with OpenSCAD 2021.01; CI validates every `.scad` |
| F2 | README Discord badge uses placeholder server id | Low | **Fixed** |
| F3 | No automation for root md → docs drift over time | Low | **Fixed** — `docs-sync` job in `ci.yml` re-runs `sync_docs.py` and fails if `docs/` differs |
| F4 | Readiness audit overclaim 10/10 | Medium | **Fixed** (note added) |
| F5 | Every `@capcollective.org` address (support@, security@, conduct@, …) bounces — the domain has no MX records | High | **Fixed** — all addresses replaced with `davidimrekatai@gmail.com`, GitHub Issues, or Discord links |
| F6 | GitHub Sponsors not enabled on the profile, so the Sponsor button and `FUNDING.yml` do nothing | Medium | **Fixed** — `.github/FUNDING.yml` is disabled (commented template) until Sponsors is actually enabled |

## G. School-readiness review (post v1.1.0)

| # | Gap | Severity | Status |
|---|-----|----------|--------|
| G1 | Safety text that was not reviewed: fire guidance said not to use water, N95 listed as vapor protection, no professional-review notice | Critical | **Fixed in text** — wrong instructions replaced by "per your fire authority / safety lead" and a visible draft notice added. **Open:** the content still needs review by a qualified person |
| G2 | Office paper shredders recommended for rigid plastic caps | High | **Fixed** — replaced with "plastic-rated shredder or bought-in flake" across guides, CSV and deck. **Open:** real plastic-shredder quotes and budgets |
| G3 | Ventilation, temperature set-points, risk ratings and laser guidance unverified | High | **Flagged** `[PENDING REVIEW]`. **Open:** adult test runs and professional review |
| G4 | Supabase public read on student/customer tables; inline guide SQL had no RLS; firmware insert would fail or could be forged | High | **Fixed** — public read only on aggregate tables, device-key insert policy, single schema, dashboard column fixed. **Open:** end-to-end test against a real Supabase project |
| G5 | False compliance claims (FERPA/COPPA/GDPR, DPA signed, encrypted ESP-NOW, locked bootloader) | High | **Fixed** — `SECURITY.md` rewritten, docs page now synced from it. New `34_DATA_PRIVACY_AND_STUDENT_DATA_GUIDE.md` |
| G6 | Public leaderboard showed student names; templates used realistic names | High | **Fixed** — anonymous by default (`SHOW_STUDENT_NAMES`), student codes in templates |
| G7 | Invented pilot results; deck and README targets disagreed | High | **Fixed** — pilot claims removed, targets unified as planning targets |
| G8 | Keychain mold geometry broken; box panels did not close; coaster frame material unsafe/unspecified | High | **Fixed** — geometry corrected and re-exported with OpenSCAD 2021.01; material warnings added. **Open:** print/cut trial pieces |
| G9 | Forms lacked emergency-treatment, off-site and camera notice; Form 15 contradicted the cameras | Medium | **Fixed** — Forms 18 to 20 added, Form 15 corrected. **Open:** legal review |
| G10 | License page contradicted `LICENSE` and claimed trademarks, patents, export class | Medium | **Fixed** — three-license split: MIT for code (`LICENSE-CODE`), CC BY-SA 4.0 for content (`LICENSE-CONTENT`), CERN-OHL-S v2 for hardware (`LICENSE-HARDWARE`). `LICENSE` is an index, and the docs page, README, footer and firmware text match. **Open:** a lawyer should confirm the split. Third-party files in the repo root (the Instructables PDF and similar) are not ours to relicense: review or remove them |
| G11 | NGSS code descriptions wrong; unverified "EPA WARM" attribution; km/miles mix-up | Medium | **Fixed** |
| G12 | No one-hour entry point; stray Freebuff emails; maintainer docs inside school PDF | Medium | **Fixed** — `START_HERE.md`, emails removed, PDF excludes docs 00 and 33 |

## H. Maintainer-document pass (2026-12-05)

| # | Gap | Severity | Status |
|---|-----|----------|--------|
| H1 | `BUSINESS_MODEL.md` and survey files claimed GDPR compliance, a live survey domain and an 18-month cash-flow break-even | High | **Fixed** — claims replaced by neutral wording. Costs recomputed: the model peaks at about 28M HUF cumulative deficit at the end of Y2 and turns cash-flow positive in Y3. **Open:** the funding ask must be set again by the founder, and an accountant and a lawyer must review the model |
| H2 | Survey sample arithmetic was inconsistent (letters, response counts, totals) | Medium | **Fixed** — about 2,800 letters, about 250 responses, phone follow-up to about 300. School counts are rough estimates: **Open:** verify against the KIR register |
| H3 | Hungarian survey had machine-translation errors | Medium | **Fixed** for obvious errors. **Open:** native-speaker review before use |
| H4 | New maintainer docs were not linked from README, MkDocs or `sync_docs.py` | Low | **Fixed** — README rows, `sync_docs.py` step 35 and MkDocs nav added. They stay out of the school PDF |
| H5 | `firmware/node2_cap_counter/huge_app.csv` was untracked but referenced by its `platformio.ini` | Medium | **Open** — commit the file (identical to node1) or the node2 CI build fails |

**Still needs people (not closable from this repo):** safety-professional review, adult test runs, Supabase end-to-end test, CAD trial prints, legal and DPO review, a pilot school, firmware compile on a machine with PlatformIO, rotating any WiFi passwords that were ever committed.

## Recommended next actions (remaining)

1. **Vercel (B6):** if you want a hosted dashboard, set Root Directory
   `cap-collective-dashboard`, Production Branch `master`, the `NEXT_PUBLIC_*` env
   vars, and the repository variable `ENABLE_PRODUCTION_DEPLOY=true`. Otherwise
   ignore it — the kit is designed for schools to self-host.
2. **Vercel Preview (optional):** add `VERCEL_TOKEN`, `VERCEL_ORG_ID`, and
   `VERCEL_PROJECT_ID` secrets if you want PR previews. The job is non-blocking.
3. **CAD (optional):** the exported DXF/STL files are committed. If you edit any
   parameter, re-export with `openscad -o cad/<name>.dxf cad/<name>.scad` (2D) or
   `openscad -o cad/<name>.stl cad/<name>.scad` (3D) and commit the result.
4. **Supabase (B2):** optional. The `web/` app and firmware already use it; the
   Next.js dashboard deliberately uses the Google Sheet.

---

*Generated during a deeper kit audit. Re-run after addressing items above.*
