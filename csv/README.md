# CSV Templates

These files are **sample/import templates**, not real program data. Numbers in
them are illustrative placeholders so formulas and conditional formatting have
something to evaluate until you replace them.

Import each file into the matching tab of the Command Center workbook described
in `03_COMMAND_CENTER_SHEETS.md` (File → Import → Replace current sheet).

| File | Tab / Purpose |
|------|----------------|
| `01_Collection_Tracker.csv` | Weekly collection log (date, location, count, weight) |
| `02_Equipment_Procurement.csv` | Equipment list, vendors, quotes, purchase status. Unit Cost is in the Currency column; Est. Total (USD) is Qty x Unit Cost, with EUR converted at an assumed 1 EUR = 1.10 USD (update it to your rate). Flake and shredder rows are placeholders: get quotes |
| `03_Student_Roles.csv` | Student roster, roles, hours, caps collected |
| `04_Product_Inventory.csv` | Product SKUs, quantities, pricing, margin |
| `05_Impact_Dashboard.csv` | Single-row impact summary used by the dashboard |
| `05b_Impact_Goals.csv` | Semester goals/targets paired with the impact tab |
| `06_Sensor_Data_Log.csv` | ESP32 sensor readings and fill levels |
| `07a_Budget_Income.csv` | Budget income lines |
| `07b_Budget_Expenses.csv` | Budget expense lines |
| `07c_Budget_Product_PnL.csv` | Product-level P&L |
| `08_Curriculum_Tracker.csv` | Standards/lesson coverage tracker |
| `reference/07_Budget_Finance.csv` | Combined five-section budget workbook (reference only) |

## Student privacy

`03_Student_Roles.csv` uses student codes (`S-001`, ...), not names. Keep the
code-to-name list in a separate file your school approves, never publish the
roster tab, and avoid subjective notes about individual students. See
`34_DATA_PRIVACY_AND_STUDENT_DATA_GUIDE.md`.

## Notes

- Keep the header row intact. The dashboard adapter matches column names such as
  `Caps Collected`, `Weight (kg)`, `Date`, `Count`, and `SKU`.
- The multi-section budget and impact tabs are split into single-table files
  (`07a`/`07b`/`07c`, `05b`) so they import cleanly. The combined workbook lives
  in `reference/`.
- Publish the finished Google Sheet to the web as CSV, then point the dashboard
  at the Sheet ID and tab `gid` values (see `.env.example`).
- Never put student names or other personal data in a publicly shared sheet.
