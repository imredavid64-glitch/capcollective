---
title: Command Center Workbook
---

# Cap Collective — Command Center Workbook
### Google Sheets Structure, Formulas & Setup Guide
**8 Tabs | Auto-calculating | Chart-ready | Grant-report-ready**

> **How to build it:** Create a new Google Sheet named **"Cap Collective Command Center"**. Create 8 tabs with the exact names below, paste the headers and starting formulas, then duplicate rows as needed. Importable CSV files for each tab are in the `csv/` folder of this kit. Tabs whose data does not fit a single header row are split into extra files (see the notes on Tabs 3 and 7); `csv/reference/` holds the combined multi-section workbook for copying formulas.

---

## TAB 1: 📊 Collection Tracker
**Purpose:** Log every collection event. Feeds all downstream calculations.

| A | B | C | D | E | F | G | H | I | J |
|---|---|---|---|---|---|---|---|---|---|
| Date | Location | Collector(s) | Cap Count | Weight (kg) | Avg Cap Mass (g) | Color Mix % (Light) | Color Mix % (Dark) | Notes | Photo Link |

**Sample rows:**
```
2026-10-09 | Cafeteria | Group A | 842 | 2.1 | 2.49 | 55 | 45 | First collection! | [link]
2026-10-16 | Cafeteria | Group B | 1176 | 2.9 | 2.47 | 60 | 40 | After assembly push | [link]
2026-10-16 | Gym | Group C | 430 | 1.1 | 2.56 | 50 | 50 | | [link]
```

**Formulas (place below data or in a summary block):**
| Cell | Formula | Meaning |
|------|---------|---------|
| K2 | `=SUM(D2:D)` | Total caps collected |
| K3 | `=SUM(E2:E)` | Total weight (kg) |
| K4 | `=IF(SUM(D2:D)=0,0,SUM(E2:E)*1000/SUM(D2:D))` | Avg cap mass (g) |
| K5 | `=SUM(D2:D)/10000` | % toward 10k goal |
| K6 | `=SUM(E2:E)*1.9` | CO₂e avoided (kg) |

Type a label for each in column L (for example `Total caps` in L2). The imported CSV
contains only the data rows; add this summary block yourself so the data table stays clean.
The Impact Dashboard reads K2, K3 and K6.

**Conditional formatting:**
- Weight column E → color scale (light to dark green)
- Cap Count D → data bar
- Row highlight if Notes contains "first"

---

## TAB 2: 🛒 Equipment Procurement Planner
**Purpose:** Track sourcing, quotes, orders, delivery. Auto-sums by tier.

| A | B | C | D | E | F | G | H | I | J |
|---|---|---|---|---|---|---|---|---|---|
| Item | Tier | Qty | Unit Cost | Currency | Est. Total (USD) | Regional Supplier | Link | Status | Lead Time (wks) |

**Tier values:** Core / FabLab / Center
**Status values:** Research / Quoted / Ordered / Received

**Sample rows:**
```
Heat Press (Transmax) | Core | 1 | 320 | EUR | =D2*E_convert | YOW! (DE) | [link] | Ordered | 2
Hand Tool Kit | Core | 2 | 45 | EUR | ... | ronixtools | [link] | Received | 1
PPE Bundle (10x) | Core | 1 | 180 | EUR | ... | Amazon.de | [link] | Ordered | 1
Secabo TC5 Press | FabLab | 1 | 950 | EUR | ... | YOW! (DE) | [link] | Research | 3
Bambu Lab A1 | FabLab | 1 | 299 | EUR | ... | Bambu | [link] | Research | 2
ESP32 + IR Kit | FabLab | 5 | 9 | USD | ... | Amazon | [link] | Ordered | 1
SDS Injection Mini 2 | Center | 1 | 3200 | EUR | ... | SDS UK | [link] | Research | 6
Trotec Speedy 50 | Center | 1 | 12000 | EUR | ... | Trotec | [link] | Research | 8
```

**Currency conversion:** Put exchange rates in a config area:
| Cell | Value |
|------|-------|
| P1 | EUR→USD |
| P2 | GBP→USD |

**Formula (F2):**
```
=IF(E2="USD",D2*C2,IF(E2="EUR",D2*C2*$P$1,D2*C2*$P$2))
```

**Tier subtotals:**
| Item | Formula |
|------|---------|
| Core Total | `=SUMIF($B:$B,"Core",$F:$F)` |
| FabLab Total | `=SUMIF($B:$B,"FabLab",$F:$F)` |
| Center Total | `=SUMIF($B:$B,"Center",$F:$F)` |
| Grand Total | `=SUM(F:F)` |

**Conditional formatting:** Status = "Received" → green; "Ordered" → yellow; "Research" → gray.

---

## TAB 3: 💰 Budget & Finance
**Purpose:** Income, expenses, P&L per product, break-even.

> **Importing this tab:** unlike the other tabs, Budget & Finance holds five
> sections that cannot share one header row, so the kit ships **three importable
> CSVs** instead of one:
>
> | File | Import into |
> |------|-------------|
> | `csv/07a_Budget_Income.csv` | Section A (Income) |
> | `csv/07b_Budget_Expenses.csv` | Section B (Expenses) |
> | `csv/07c_Budget_Product_PnL.csv` | Section C (P&L by Product) |
>
> `csv/reference/07_Budget_Finance.csv` is the combined reference sheet (all five
> sections, `#`-prefixed section headers). Use it to copy the formulas, not to
> import. Sections D and E are pure formulas — build them by hand from the layout
> below.

### Section A: Income
| A | B | C | D |
|---|---|---|---|
| Date | Source | Category | Amount (USD) |
```
2026-10-01 | PTA Grant | Grant | 1500
2026-11-15 | Coaster sales | Product | 240
2026-11-20 | Café sponsorship | Sponsorship | 300
```
**Formula:** `=SUM(D2:D)` → Total Income

**Category subtotals:** `=SUMIF(C:C,"Grant",D:D)` etc.

### Section B: Expenses
| A | B | C | D |
|---|---|---|---|
| Date | Item | Category | Amount (USD) |
```
2026-10-05 | Heat press | Equipment | 350
2026-10-20 | Baking paper | Consumable | 25
2026-11-01 | PPE restock | Consumable | 90
```
**Category subtotals:** Equipment / Consumable / Maintenance / Marketing

### Section C: P&L by Product
| A | B | C | D | E | F | G |
|---|---|---|---|---|---|---|
| Product | Units Made | Units Sold | Price | Revenue | Material Cost | Margin % |
```
Coaster (set) | 60 | 40 | 10 | =C2*D2 | =C2*2.5 | =IF(E2=0,0,(E2-F2)/E2)
Desk Organizer | 30 | 18 | 15 | ...
Keychain | 120 | 95 | 4 | ...
```
**Formula (G2):** `=(E2-F2)/E2` formatted as %.

### Section D: Break-Even Calculator
Break-even must divide **dollars by dollars**. Do not use the average of the Margin %
column (a percentage) as the divisor: it makes the break-even look about 7 times too large.

| A | B |
|---|---|
| Fixed Costs (equipment) | `=SUMIF(C:C,"Equipment",D:D)` over the Section B expense rows |
| Avg Margin per Unit (USD) | `=(SUM(E2:E4)-SUM(F2:F4))/SUM(C2:C4)` over the Section C rows |
| Break-Even Units | `=ROUNDUP(B1/B2,0)` |
| Break-Even Revenue (USD) | `=B3*(SUM(E2:E4)/SUM(C2:C4))` |

**Worked example** (sample data above): revenue $1,050, material cost $211, 153 units
sold, so margin per unit = $839 / 153 = **$5.48**. Equipment cost $350 gives
break-even of 350 / 5.48 = **64 units**, or about **$439** of revenue. (Row numbers in
this table are relative to where you place each section; in
`csv/reference/07_Budget_Finance.csv` they are already set for the stacked layout.)

### Section E: Net Position
| A | B |
|---|---|
| Total Income | `=Income!Total` |
| Total Expenses | `=Expenses!Total` |
| **Net Balance** | `=B1-B2` |
| Reinvestment to Garden | `=B3*0.5` |

---

## TAB 4: 📚 Curriculum & Lesson Tracker
**Purpose:** Map lessons, standards, and completion status.

| A | B | C | D | E | F | G | H |
|---|---|---|---|---|---|---|---|
| Grade Band | Unit | Lesson | Standard(s) | Duration | Materials | Status | Teacher Notes |

**Sample rows:**
```
K-2 | Sorting | What Are Plastic Caps? | K-ESS3-3, 2-PS1-1 | 45 min | Cap pile, worksheets | Delivered | Worked great!
3-5 | Build | Build the Box | 3-5-ETS1-1 | 90 min | Box kits, glue | Planned | Need more clamps
6-8 | Tech | Programming the Counter | MS-ETS1-2 | 90 min | ESP32 kits | Planned | 
9-12 | Systems | Systems Optimization | HS-ETS1-3 | 90 min | Command Center | Planned |
```

**Status values:** Planned / Delivered / Assessed
**Summary formulas** (put them in column J, outside the A to H data table, so the lesson
count stays correct):
- J2, lessons delivered: `=COUNTIF(G2:G,"Delivered")`
- J3, completion %: `=IF(COUNTA(C2:C)=0,0,COUNTIF(G2:G,"Delivered")/COUNTA(C2:C))`

With the four sample lessons and one delivered, completion is 1 / 4 = **25%**.

---

## TAB 5: 👥 Student Roles & Scheduling
**Purpose:** Track certifications, shifts, hours.

| A | B | C | D | E | F | G | H | I | J |
|---|---|---|---|---|---|---|---|---|---|
| Student Code | Grade | Role(s) | Shift | Safety Cert? | Shredder Cert? | Press Cert? | Laser Cert? | Hours Logged | Notes |

**Privacy:** use a student code (for example `S-001`) in this tab, not a full name, and keep the code-to-name list in a separate school-approved file. Never publish this tab. Avoid subjective notes about students. See `34_DATA_PRIVACY_AND_STUDENT_DATA_GUIDE.md`.

**Sample rows:**
```
S-001 | 7 | Collection Captain | Mon | Yes | No | No | No | 12 | 
S-002 | 8 | Shredder Op | Wed | Yes | Yes | No | No | 8 | 
S-003 | 10 | Data Analyst | Fri | Yes | Yes | Yes | Yes | 20 | 
```

**Certification values:** Yes / No / Pending
**Summary:** the imported CSV holds only student rows. Add this block in column L, outside
the A to J data table, so the totals never count their own labels and are never read as
students. The Impact Dashboard reads L2 and L3.

| Cell | Metric | Formula |
|------|--------|---------|
| L2 | Total students | `=COUNTA(A2:A)` |
| L3 | Safety-certified | `=COUNTIF(E2:E,"Yes")` |
| L4 | Total hours | `=SUM(I2:I)` |
| L5 | Shredder-ready (6+) | `=COUNTIFS(B2:B,">=6",F2:F,"Yes")` |

Put the matching label in column M (for example `Total students` in M2).

**Rotation helper:** Add a column "Next Rotation" with `=I2+14` logic or manual dates.

---

## TAB 6: 🏪 Product Inventory & Sales
**Purpose:** Track SKUs, stock, sales, margin, bestsellers.

| A | B | C | D | E | F | G | H | I | J | K |
|---|---|---|---|---|---|---|---|---|---|---|
| SKU | Product | Batch # | Qty Made | Qty Sold | Qty In Stock | Price | Revenue | Material Cost | Margin % | Customer Type |

**Sample rows:**
```
CST-001 | Coaster Set | B001 | 60 | 40 | 20 | 10 | =E2*G2 | 2.50 | =IF(G2=0,0,(G2-I2)/G2) | Student
KEY-001 | Keychain | B002 | 120 | 95 | 25 | 4 | =E3*G3 | 0.60 | =IF(G3=0,0,(G3-I3)/G3) | Community
ORG-001 | Desk Organizer | B003 | 30 | 18 | 12 | 15 | =E4*G4 | 4.00 | =IF(G4=0,0,(G4-I4)/G4) | Staff
```

**Material Cost (column I) is the material cost of one unit, typed in by you.** Margin %
is then the unit margin: price minus unit cost, divided by price.

**Row formulas (copy down):**
| Metric | Formula |
|--------|---------|
| Qty In Stock (F) | `=D2-E2` |
| Revenue (H) | `=E2*G2` |
| Margin % (J) | `=IF(G2=0,0,(G2-I2)/G2)` |
| Reorder Alert | `=IF(F2<10,"REORDER","OK")` |

**Summary block** (column M, outside the A to K data table; the imported CSV holds only
product rows):
| Cell | Metric | Formula |
|------|--------|---------|
| M2 | Total made | `=SUM(D2:D)` |
| M3 | Total sold | `=SUM(E2:E)` |
| M4 | Total revenue | `=SUM(H2:H)` |
| M5 | Best seller | `=INDEX(B2:B,MATCH(MAX(E2:E),E2:E,0))` |

**Customer Type values:** Student / Staff / Community / Online / B2B

---

## TAB 7: 🌍 Impact Dashboard
**Purpose:** Summary view. All charts feed here. Export for reports/grants.

> **Importing this tab:** the metrics block imports from
> `csv/05_Impact_Dashboard.csv` (Metric / Value / Formula Reference). In the
> Value column (B), type each formula from the Formula Reference column (C), then
> delete column C if you like. The Goals Tracker is a second table with its own
> header — import `csv/05b_Impact_Goals.csv` into its **own tab** named
> "Impact Goals" (its status formulas use `B2>=C2`, which only works when the
> table starts in row 1), or build it by hand from the layout at the bottom of
> this section.
>
> The formulas read the summary cells you add to the other tabs: `K2`, `K3`, `K6`
> on Collection Tracker, `L2`, `L3` on Student Roles (see those tabs).

### Key Metrics Block
| Metric | Value | Formula |
|--------|-------|---------|
| Caps Collected | | `='Collection Tracker'!K2` |
| Weight Diverted (kg) | | `='Collection Tracker'!K3` |
| Products Made | | `=SUM('Product Inventory'!D2:D1000)` |
| Products Sold | | `=SUM('Product Inventory'!E2:E1000)` |
| Revenue (USD) | | `=SUM('Product Inventory'!H2:H1000)` |
| Students Engaged | | `='Student Roles'!L2` |
| Students Certified | | `='Student Roles'!L3` |
| CO₂e Avoided (kg) | | `='Collection Tracker'!K6` |
| Est. Recycling Value (€) | | `='Collection Tracker'!K3*0.35` |
| Participation % | | `='Student Roles'!L2/<school enrolment>*100` (type your school's enrolment number into a cell and reference it) |

### Charts to Build (Insert → Chart)
1. **Weekly Collection Trend** — Line chart of Date vs Cap Count
2. **Product Mix** — Pie chart of Product vs Qty Sold
3. **Revenue vs Cost** — Column chart, two series
4. **Participation** — Gauge or radial for % target
5. **Collection by Location** — Bar chart from Collection Tracker
6. **Caps by Color** — Stacked bar (light/dark mix)

### Goals Tracker
| Goal | Current | Target | Status |
|------|---------|--------|--------|
| Caps | `='Impact Dashboard'!B2` | 10000 | `=IF(B2>=C2,"✅ ACHIEVED","⬆ "&ROUND(C2-B2,0)&" to go")` |
| Weight (kg) | `='Impact Dashboard'!B3` | 35 | same pattern in row 3 |
| Revenue | `='Impact Dashboard'!B6` | 500 | same pattern in row 4 |
| Participation % | `='Impact Dashboard'!B11` | 80 | same pattern in row 5 |

(The imported `05b` CSV ships the simpler `ACHIEVED` / `TO GO` status. "Current" is
blank in the CSV: fill it with the formulas above. `B11` is the Participation % row
you add under the nine imported metrics.)

---

## TAB 8: 📡 Sensor Data Log (API-Connected)
**Purpose:** Auto-feed from ESP32/Arduino via webhook (Google Apps Script) or manual.

| A | B | C | D | E | F | G |
|---|---|---|---|---|---|---|
| Timestamp | Bin ID | Count | Fill % | Temperature (°C) | Status | Source |

**Sample rows:**
```
2026-10-16 08:14:22 | CAFE-01 | 842 | 42 | 22 | OK | ESP32
2026-10-16 08:19:45 | GYM-01 | 430 | 28 | 23 | OK | ESP32
2026-10-16 15:02:11 | CAFE-01 | 890 | 45 | 24 | OK | ESP32
```

**Fill % formula (if not sent):** `=MIN(100,ROUND(C2/2000*100,0))` (2000 cap capacity)
**Status logic:** `=IF(D2>=90,"FULL — COLLECT NOW",IF(D2>=70,"Monitor","OK"))`

### Webhook Setup (Google Apps Script)
```javascript
function doPost(e) {
  var sheet = SpreadsheetApp.getActiveSpreadsheet().getSheetByName("Sensor Data Log");
  var data = JSON.parse(e.postData.contents);
  sheet.appendRow([
    new Date(), data.binId, data.count, data.fill,
    data.temp, "OK", "ESP32"
  ]);
  return ContentService.createTextOutput("OK");
}
```
*Deploy → New deployment → Web app → Anyone can access → copy URL → paste into ESP32 code.*

---

## SETUP CHECKLIST
- [ ] Create sheet named "Cap Collective Command Center"
- [ ] Add 8 tabs with exact names above
- [ ] Paste headers & formulas
- [ ] Set currency rates in Procurement tab (P1, P2)
- [ ] Build 6 charts on Impact Dashboard
- [ ] Set conditional formatting on Trackers
- [ ] Share read-only "Impact Dashboard" publicly (for website embed)
- [ ] Set up Apps Script webhook (if using sensors)
- [ ] Test with 1 sample row per tab, then clear samples

---

## COLOR/FORMAT STANDARD
| Element | Color | Hex |
|---------|-------|-----|
| Header rows | Dark green | #1B5E20 |
| Sub-headers | Light green | #A5D6A7 |
| Input cells | Pale yellow | #FFF9C4 |
| Calculated cells | Light gray (locked) | #ECEFF1 |
| Alerts | Red | #EF9A9A |
| Goals achieved | Green | #C8E6C9 |

**Font:** Roboto or Arial. Numbers right-aligned, text left.

---
*Command Center v1.0 — pairs with Teacher Implementation Guide & Launch Deck.*
