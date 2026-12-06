---
title: School Survey (English)
---

# Cap Collective — School Survey (English Mirror)

> **Goal:** 300+ responses, 15 depth interviews. No student data is collected. The survey is designed to
> avoid personal data, but Q22 asks for contact details, which are personal data. Confirm the legal basis,
> privacy notice and retention period with your data-protection officer or a lawyer before launch.
> **Segmentation:** School type, maintainer, county, settlement size, disadvantage %.

---

## Questionnaire (23 items, ~5 min)

### A. School Details (for segmentation, name optional)

| # | Question | Type | Options / Validation |
|---|----------|------|---------------------|
| 1 | School name | Short text | – |
| 2 | School type | Single choice | Primary / Gymnasium / Vocational gymnasium / Vocational school / Special needs / Other |
| 3 | Maintainer | Single choice | State (Klebelsberg) / Church / Foundation / Public benefit nonprofit / Private / Other |
| 4 | County | Single choice | Budapest, Baranya, Bács-Kiskun, Békés, Borsod-Abaúj-Zemplén, Csongrád-Csanád, Fejér, Győr-Moson-Sopron, Hajdú-Bihar, Heves, Jász-Nagykun-Szolnok, Komárom-Esztergom, Nógrád, Pest, Somogy, Szabolcs-Szatmár-Bereg, Tolna, Vas, Veszprém, Zala |
| 5 | Settlement type | Single choice | Budapest / County seat / Town (>20k) / Small town (5–20k) / Large village (2–5k) / Village (<2k) |
| 6 | Disadvantaged student % | Single choice | 0–10% / 11–30% / 31–50% / 51%+ / Don't know |

### B. Current Practice

| # | Question | Type | Options |
|---|----------|------|---------|
| 7 | Sustainability programs running? | Multi-select | Eco-School (Ökoiskola) / Tiszta Magyarország / Waste sorting / Composting / Gardening / Sustainability Theme Week / Other / None |
| 8 | Currently collecting plastic caps? | Single choice | Yes, regularly / Yes, occasionally / No, but planning / No, not planning |
| 9 | If yes: estimated caps per semester | Single choice | <500 / 500–2,000 / 2,000–5,000 / 5,000–10,000 / 10,000+ / Don't know |
| 10 | Workshop / makerspace / tech room? | Single choice | Yes, equipped / Yes, basic / No / Planned |
| 11 | Equipment available? | Multi-select | 3D printer / Laser cutter / CNC mill / Heat press / Shredder / Screw extruder / Measurement tools / Other / None |

### C. Capacity & Decision-Making

| # | Question | Type | Options |
|---|----------|------|---------|
| 12 | Teacher hours/week for project work? | Single choice | 0 / 1–2 / 3–4 / 5+ / Only in homeroom |
| 13 | Safety officer / fire expert on site? | Single choice | Yes, in-house / Yes, external contract / No, but access / Don't know |
| 14 | Who decides on 500k–5M HUF purchase? | Multi-select | Principal / Maintainer (Klebelsberg/church/foundation) / School board / Parents' association / Grant-funded / Other |
| 15 | Grant writing capacity? | Single choice | Yes, in-house / Yes, external partner / No, but willing to learn / No |

### D. Interest & Model Preference

| # | Question | Type | Options |
|---|----------|------|---------|
| 16 | How interesting is Cap Collective? (1–5) | Likert 1–5 | 1 = Not at all … 5 = Very interesting |
| 17 | Most attractive implementation model? | Single choice | **Free kit** (open-source materials, self-source) / **Training + certification** (paid, teacher training) / **Turnkey hardware kit** (delivered, installed, warranted) / **Sponsored school** (sponsor pays, free to school) / **Not interested** |
| 18 | What would school/maintainer pay? (multi) | Multi-select | Teacher training: ____ HUF/person / Hardware kit (Core): ____ HUF / Hardware kit (FabLab): ____ HUF / Hosted dashboard: ____ HUF/yr / Grant success fee: ____% / Nothing |

### E. Barriers & Fit

| # | Question | Type | Options |
|---|----------|------|---------|
| 19 | Top 3 barriers? (max 3) | Multi-select (max 3) | Safety / Space / Teacher time / Cost / Expertise / Curriculum fit / Parent pushback / Maintainer approval / Other |
| 20 | Fits NAT / Sustainability Theme Week / Eco-School? | Single choice | Yes, well / Partially / No / Don't know |

### F. Follow-Up

| # | Question | Type | Options |
|---|----------|------|---------|
| 21 | Willing to give 30-min depth interview? | Single choice | Yes / No |
| 22 | If yes: contact (name, email, phone, role) | Long text | – |
| 23 | Data processing consent (GDPR Art. 6; legal basis to be confirmed) | Single choice (required) | I agree that my school-level responses may be used for research, reported anonymously. If I give contact details in Q22, I agree they may be used to arrange the interview. No student data is collected. |

---

## Depth Interview Guide (30 min, 15 participants)

1. **Decision chain:** Who and how decides on program adoption? What documents are needed?
2. **Budget cycle:** When do they plan, purchase, launch? (Sep–Oct planning, Jan–Mar purchasing, Sep launch)
3. **Safety culture:** How are machines, chemicals, fire safety handled? External audit?
4. **Cap supply:** Real volumes? How would they collect regularly? (Tethered caps, deposit return, school buffet, community drives)
5. **Sponsor history:** Past corporate support? Form? (Cash, equipment, expertise, venue)
6. **Teacher turnover:** How ensure continuity? Handover protocol?
7. **Success metrics:** What counts as success in 6 months? (kg caps, products, students, revenue, media)
8. **Wish list:** Magic wand — what would you change?

---

## Technical Implementation

| Item | Decision |
|------|----------|
| Platform | LimeSurvey (self-hosted; domain to be decided) |
| Languages | Hungarian (required), English (optional toggle) |
| Data protection | No student data is collected. Responses are school-level and pseudonymized where possible. Q22 contact details are personal data: confirm with a DPO or lawyer whether a DPIA, a privacy notice and a retention period are needed. |
| Outreach | **Postal first** (~2,800 printed letters + QR code). Email only where explicit consent exists; confirm the rules for contacting schools with your DPO. |
| Follow-up | Phone up to 500 non-respondents (via school office) to bring ~250 letter responses to ~300 |
| Incentive | Printed Cap Collective quick-start guide + sample coaster/keychain |

---

## Sample Size Calculation

School counts are rough estimates. Check them against the KIR register before printing. The two tables
are two cuts of the same mailing: the letter total is taken from the school-type table, and the geography
table is a quota check whose rows overlap with it and do not add up to exactly the same mailing.

**By school type (sets the mailing size)**

| Segment | Schools (KIR) | Target responses | Expected rate | Mail out |
|---------|---------------|------------------|---------------|----------|
| State primary | ~1,800 | 100 | 6% | 1,700 |
| Church/foundation primary | ~300 | 50 | 15% | 330 |
| Vocational | ~400 | 50 | 12% | 420 |
| Gymnasium | ~350 | 50 | 14% | 360 |
| **Total** | **~2,850** | **~250** | **~9% avg** | **~2,800 letters** |

**By geography (quota check)**

| Segment | Schools (KIR) | Target responses | Expected rate | Mail out |
|---------|---------------|------------------|---------------|----------|
| Budapest | ~300 | 80 | 25% | 320 |
| County seats | ~400 | 80 | 18% | 450 |
| Rural | ~2,200 | 90 | 4% | 2,200 |

The letters should yield about 250 responses. Phone follow-up to up to 500 non-respondents is planned to reach the 300 target.

---

## Deliverables

1. **Survey Findings Brief** (3-page PDF): response rates, segmentation, top 3 barriers, willingness-to-pay, pilot candidate list.
2. **Raw data** (CSV, anonymized), planned: `csv/survey_2026_HU.csv`.
3. **Interview themes** (coded, 15×30 min), planned: `docs/research/interview_themes_2026.md`.
4. **Pilot recruitment pipeline** (CRM: Airtable/Notion) — 50 interested → 10 MOU → 2 pilot.

---

*Version: 1.1 | Updated: 2026-12-05 | Owner: Founder*
