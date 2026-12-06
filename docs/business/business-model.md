---
title: Business Model
---

# Cap Collective — Business Model (Investor Draft)

> Version: 1.1-draft | Currency: HUF | Date: 2026-12-05
> Status: Pre-revenue, pre-pilot. All figures are modeled assumptions — replace with survey & pilot data.
> This is a maintainer document, not part of the school kit. It is not financial, legal or tax advice;
> have an accountant and a lawyer review it before it goes to any investor.

---

## 1. Value Proposition

**For schools:** Free, curriculum-aligned K–12 circular-economy program that turns waste into revenue, STEM learning, and community impact. No upfront cost for the "Core" tier if sponsored.

**For sponsors (beverage, retail, municipalities):** Measurable CSR/ESG impact — kg plastic diverted, students reached, branded coasters in homes. One sponsor = one school fully equipped.

**For investors:** Asset-light platform play. The kit is open-source (MIT/CC BY-SA/CERN-OHL). Revenue comes from services around it: training, hardware kits, hosted dashboard, sponsor packages, grant success fees. The intended moat is teacher network, curriculum lock-in, impact data and brand trust (none of these exists yet; see section 6).

---

## 2. Revenue Lines (HUF, Annual)

| Line | Unit | Price (HUF) | Y1 Volume | Y1 Revenue | Y2 Volume | Y2 Revenue | Y3 Volume | Y3 Revenue | Margin | Notes |
|------|------|-------------|-----------|------------|-----------|------------|-----------|------------|--------|-------|
| **Teacher training + certification** | per teacher | 120,000 | 20 | 2.4M | 60 | 7.2M | 150 | 18.0M | 85% | 2-day course (accreditation to be sought); recurring renewals |
| **Core hardware kit** (shredder, press, molds, PPE, sensors) | per school | 450,000 | 5 | 2.25M | 15 | 6.75M | 30 | 13.5M | 35% | Sourced, tested, warranted; drop-ship |
| **FabLab hardware kit** (adds injection molder, laser, CNC) | per school | 1,800,000 | 2 | 3.6M | 8 | 14.4M | 20 | 36.0M | 30% | For vocational/technical schools |
| **Sponsor-a-school package** | per sponsor/school | 2,500,000 | 3 | 7.5M | 10 | 25.0M | 25 | 62.5M | 60% | Brand on products, impact report, school naming |
| **Hosted dashboard (SaaS)** | per school/yr | 60,000 | 10 | 0.6M | 40 | 2.4M | 100 | 6.0M | 90% | Multi-tenant Next.js on Vercel/Supabase |
| **Grant writing success fee** | % of grant won | 10% | 30M won | 3.0M | 100M won | 10.0M | 250M won | 25.0M | 95% | Erasmus+, NKFIH, EIT, county calls |
| **Total ARR** | | | | **19.35M** | | **65.75M** | | **161.0M** | ~60% blended | |

Blended margin is the revenue-weighted average of the line margins above (61% Y1, 60% Y2, 60.5% Y3).

**Key assumptions:**
- Y1: 2 pilot schools + 3 sponsored + 5 paying Core + 2 FabLab + 10 SaaS
- Y2: 15 Core + 8 FabLab + 10 sponsored + 40 SaaS (word-of-mouth + survey pull)
- Y3: National scale via county/ministry partnership; 30 Core + 20 FabLab + 25 sponsored + 100 SaaS
- Training attach rate: 2 teachers/school initially, 4 at scale
- Sponsor retention: 80% YoY; school churn <10%

---

## 3. Cost Structure (HUF, Annual)

| Category | Y1 | Y2 | Y3 | Notes |
|----------|-----|-----|-----|-------|
| **Personnel** (founder 50%, ops 1 FTE, dev 0.5 FTE, trainer 0.5 FTE) | 18.0M | 36.0M | 60.0M | HUF 1.5M/mo blended avg |
| **Hardware COGS** (Core + FabLab kits sold) | 4.0M | 14.5M | 34.0M | 65% of Core revenue + 70% of FabLab revenue (the inverse of the 35% / 30% margins above) |
| **Sponsor package delivery** | 3.0M | 10.0M | 25.0M | 40% of sponsor revenue (inverse of the 60% margin): equipment, branding, impact report |
| **Safety review & certification** | 0.5M | 0.2M | 0.3M | One-time + annual audit; quote not yet obtained |
| **Trademark / legal / IP** | 0.8M | 0.3M | 0.5M | HIPO + EUIPO + contracts |
| **Survey & research** | 1.2M | 0.5M | 0.3M | LimeSurvey, print, phone, incentives |
| **Pilot hardware (2 schools)** | 1.5M | — | — | Core kits donated |
| **Translation & NAT mapping** | 0.6M | 0.2M | 0.1M | HU/EN, curriculum alignment |
| **Hosting / tools / SaaS** | 0.5M | 1.2M | 2.5M | Vercel Pro, Supabase, LimeSurvey, domain, email |
| **Travel / meetings / events** | 1.0M | 2.0M | 3.5M | School visits, conferences, sponsor pitches |
| **Marketing / content / video** | 0.8M | 1.5M | 3.0M | Case studies, demo videos, deck updates |
| **Contingency (15%)** | 4.8M | 10.0M | 19.4M | 15% of the lines above |
| **Total Opex** | **36.7M** | **76.4M** | **148.6M** | |

Training, SaaS and grant-fee delivery costs are assumed to sit inside Personnel and Hosting, so they have no separate row.

---

## 4. Cash Flow & Funding Need

| | Y1 | Y2 | Y3 |
|---|---|---|---|
| Revenue | 19.35M | 65.75M | 161.0M |
| Opex | 36.7M | 76.4M | 148.6M |
| **Net Cash Flow** | **-17.3M** | **-10.6M** | **+12.4M** |
| Cumulative | -17.3M | -27.9M | -15.5M |

The model turns cash-flow positive during Y3 and does not recover the cumulative deficit within three years.
The peak cumulative deficit is about **28M HUF** (end of Y2).

**Funding need:** the earlier draft asked for 25M HUF, which does not cover the peak deficit under these
assumptions. Set the ask only after the assumptions are revised with survey and pilot data. Ways to close the gap:
slower hiring (personnel is the largest line), higher sponsor revenue, or grant income (not counted above except
as the success fee).
- Illustrative use of funds (share of the ask): 40% personnel, 20% hardware COGS (pilot + demo kits), 15% survey & safety, 10% legal/IP, 15% marketing/travel.

**Investor return scenarios (illustrative, not an offer):**
- Revenue share: 5% of ARR until 3x cash returned, then 2% in perpetuity (cap at 10x).
- Or equity: for example 10–15% at a pre-money valuation to be negotiated. This requires Kft. incorporation, and valuation, securities and tax questions need a lawyer.

---

## 5. Go-to-Market (Hungary First)

| Channel | Motion | Y1 Target | Owner |
|---------|--------|-----------|-------|
| **Survey pull** | 300 responses → 50 interested → 10 pilots → 5 paying | 5 Core, 2 FabLab | Founder |
| **Sponsor outreach** | Beverage (Coca-Cola HU, Heineken HU), retail (SPAR, Tesco, Lidl), municipalities, waste managers (FKF, MOHU) | 3 sponsors | Founder + advisor |
| **Teacher networks** | MATE, Digital Theme Week, Ökoiskola network, BME/ELTE maker communities | 20 trained teachers | Trainer |
| **Grant pipeline** | Erasmus+ KA2 (consortium lead), NKFIH "Társadalmi Innováció", county calls | 30M HUF won | Founder + grant writer |
| **Viral / product** | Students sell coasters → parents see → other schools ask | Organic | Students |

**Sales cycle:** 3–6 months (school budget cycle: Sep–Oct planning, Jan–Mar purchasing, Sep launch).
**Decision makers:** Principal → maintainer (Klebelsberg / church / foundation) → school board → parents' association.

---

## 6. Moat & Defensibility

| Layer | Strength | Evidence Needed |
|-------|----------|-----------------|
| **Curriculum lock-in** | Mapped to NAT, NGSS, IB; teacher-certified; hard to replace | NAT mapping doc, teacher NPS > 40 |
| **Impact data** | Real-time dashboard, verified kg/CO2e, sponsor-grade reports | Pilot data, third-party audit |
| **Brand trust** | Trademark and safety review (both still to be obtained), open-source transparency | TM registration, safety report |
| **Hardware supply chain** | Tested BOM, warranted, drop-ship — schools don't source | Supplier contracts, COA docs |
| **Teacher community** | Certified trainers, Slack/Discord, annual meetup | 50+ certified teachers by Y2 |
| **Sponsor switching cost** | Branded products in homes, annual impact report | Retention > 80% |

---

## 7. Risk Register (Top 10)

| # | Risk | Likelihood | Impact | Mitigation | Owner | Status |
|---|------|------------|--------|------------|-------|--------|
| R1 | Cap supply drops (tethered caps + deposit return) | High | High | Survey Q on loose-cap volume; pilot collection test; design for PET flake too | Founder | Survey Q added |
| R2 | Safety incident / liability | Low | Critical | Professional review before any school use; insurance; waivers; temp logs | Founder | Open — review not yet booked |
| R3 | No trademark → brand dilution | Medium | High | File HIPO + EUIPO now | Founder | Week 0 action |
| R4 | Schools won't pay (budget freeze) | Medium | Medium | Sponsor model = free to school; grant writing service | Founder | 3 sponsors Y1 |
| R5 | Teacher turnover kills program | High | Medium | 2+ certified teachers/school; handover guide (doc 27); student-led | Trainer | Doc 27 exists |
| R6 | Competitor copies kit (open source) | High | Low | Moat = services, not kit; brand + data + community | Founder | Brand + data |
| R7 | GDPR / student data violation | Low | Critical | Follow doc 34; keep student PII out of the dashboard; get legal or DPO advice on whether a DPIA is needed | Founder | Open — no legal review yet |
| R8 | Investor expects equity, not revenue share | Medium | High | Agree term sheet in writing Week 0 | Founder | Week 0 action |
| R9 | Hardware supply chain disruption | Low | Medium | 2 suppliers per critical item; local 3D-print fallback for molds | Ops | BOM documented |
| R10 | OTIO / grant rejected | Medium | High | Revenue model works without grants; grants = accelerator | Founder | Self-sustaining |

---

## 8. Milestones (Next 12 Months)

| Month | Milestone | Success Metric |
|-------|-----------|----------------|
| 0 (Dec) | Repo tagged, entity chosen, TM filed, investor term sheet | Git tag, TM app #, signed LOI |
| 1 (Jan) | Survey live, safety review booked, HU MVP translated | ~2,800 letters sent, review date, 4 HU files |
| 2 (Feb) | Survey 200 responses, 2 pilot MOUs signed | 200 complete, 2 MOUs |
| 3 (Mar) | Safety review passed, press test done, first coasters | Report + photos + video |
| 4 (Apr) | 3 sponsor LOIs, 5 teacher training signups | LOIs, paid training deposits |
| 5 (May) | First 3 Core kits delivered, dashboard HU live | Kits shipped, locale switch works |
| 6 (Jun) | Y1 revenue > 10M HUF, 10 schools active | ARR tracking |
| 9 (Sep) | 15 schools, 30 teachers trained, Erasmus+ submitted | School count, teacher count, grant submitted |
| 12 (Dec) | Y1 revenue near the 19M HUF modeled; cash-flow break-even is expected in Y3, not Y1 | Actual vs modeled revenue, cash balance, burn rate |

---

## 9. Cap Table (Proposed)

| Holder | % | Type | Notes |
|--------|---|------|-------|
| Founder | 70–75% | Common | Vesting 4yr/1yr cliff |
| Investor (pre-seed) | 10–15% | Preferred / SAFE | Amount and terms to be set (see section 4) |
| ESOP | 10–15% | Options | For trainer, dev, ops hires |
| Advisors | 1–2% | Options | 0.25–0.5% each, 2yr vest |

*Requires Hungarian Kft. incorporation. Alternative: SAFE/convertible note first, equity at priced round.*

---

## 10. Appendices

Existing files:

- `SURVEY_QUESTIONS_HU.md` — Hungarian questionnaire (23 items)
- `SURVEY_QUESTIONS_EN.md` — English mirror
- `LICENSE-CODE` — MIT
- `LICENSE-CONTENT` — CC BY-SA 4.0
- `LICENSE-HARDWARE` — CERN-OHL-S v2

Planned, not yet written:

- `GRANT_OTIO_ROUND2.md` — Application skeleton
- `PILOT_MOU_TEMPLATE.md` — School MOU
- `SPONSOR_PACKAGE.md` — Sponsor tiers & deliverables
- `TRAINING_CURRICULUM.md` — 2-day teacher training outline
- `FINANCIAL_MODEL.xlsx` — Full 3-year monthly model

---

*This document is the single source of truth for the business model. Update monthly. All figures in HUF unless noted.*
