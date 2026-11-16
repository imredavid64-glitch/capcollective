---
title: Data Privacy & Student Data Guide
---

# Cap Collective — Data Privacy & Student Data Guide
### What data the program touches, where it goes, and what your IT office will ask

> **This guide is not legal advice and does not make your program compliant with any law.**
> Privacy rules differ by country, state and district (for example FERPA and COPPA in the
> US, GDPR and UK GDPR in Europe, and others elsewhere). Give this guide to your school's
> IT lead or data-protection officer and follow their decisions over anything written here.

---

## 1. THE SHORT VERSION

1. **Use student codes (`S-014`), not names,** in every spreadsheet or database that lives in the cloud.
2. **Public pages show totals only.** No names, photos, grades or per-student numbers.
3. **Keep the code-to-name list** in one school-approved place, with named staff access.
4. **Approve every cloud tool** (Google Sheets, Supabase, Vercel, email) with your IT office before real data goes in.
5. **Tell families** what is collected (Form 15) and about any cameras (Form 20).
6. **Delete** per-student data at handover or the end of the year, unless your policy says otherwise.

---

## 2. WHAT DATA THE KIT CAN TOUCH

| Data | Where it can appear | Sensitivity | Recommended handling |
|------|--------------------|-------------|----------------------|
| Student names, grades, roles, certifications | Student Roles tab, `students` table, leaderboard | **High** (children) | Student codes only in cloud tools; names in one approved place |
| Hours logged, caps collected per student | Student Roles tab, leaderboard | Medium | Aggregate or class-level on public pages |
| Photos and video of students | Posters, social media, reports | **High** | Only with a signed photo release (Form 9); never in dashboards |
| Medical details and emergency contacts | Forms 8 and 18 | **High** | Paper in a locked cabinet or an approved system. Never in Sheets, the dashboard or Supabase |
| Customer emails | Store sales (`sales.customer_email`) | Medium | Do not collect unless needed; keep out of public tables |
| Money and budget | Command Center budget tabs | Medium | School finance system is the record |
| Cap counts, weights, bin levels | Sensors, Sheets, Supabase | Low (no people) | Fine for public dashboards |
| Camera frames (optional IoT nodes) | Node 1 and Radio Tower cameras | **High if they could show people** | Processed in memory and discarded by the shipped firmware. See section 5 |

---

## 3. THIRD-PARTY SERVICES (CHECKLIST FOR YOUR IT OFFICE)

Each service below stores or processes data on your school's behalf. Your school, not the
kit, must approve it and sign any data-processing agreement it needs.

| Service | Used for | Data it may hold | Ask / check |
|---------|----------|------------------|-------------|
| Google Workspace / Sheets | Command Center workbook | Roster, hours, budget | Is it already approved? A **published** sheet is readable by anyone with the link, so publish only tabs with no personal data |
| Supabase | Optional IoT counts and live dashboard | Cap counts (public), other tables (private) | Data region; agreement; keep `students`, `sales`, `collection_events` private (the schema does) |
| Vercel / Netlify | Hosting the dashboard | Access logs | Agreement; no personal data in the app |
| GitHub / GitHub Pages | Docs site, this repo | Nothing personal | Do not commit rosters, photos or credentials |
| Email / newsletter tool | Family and press emails | Email addresses | Consent; unsubscribe; agreement |
| Payment platforms | Online store | Customer payment data | Platform seller terms (age limits, identity checks). A school or district entity, not a student, is the seller |
| Discord | Community help | Anything students post | Keep students out of public servers unless your policy allows |

---

## 4. CONFIGURATION THAT PROTECTS STUDENTS

- **Leaderboard:** The dashboard shows "Student 1, Student 2, ..." by default. Set `SHOW_STUDENT_NAMES=true` only with family consent and IT approval. Prefer class or team leaderboards.
- **Supabase:** Run `cap-collective-dashboard/supabase_schema.sql` unchanged. Only `cap_counts` and `impact_metrics` are publicly readable. Do not add public read to other tables. Never put the `service_role` key in firmware or a web page.
- **Google Sheet:** Keep the Student Roles tab private. If the dashboard needs it, publish a separate tab with codes and no notes.
- **Notes about students:** Avoid subjective notes ("natural leader"). Keep only what the program needs.
- **Credentials:** Keep Wi-Fi, Supabase and API keys in `secrets.h` or environment variables. Rotate them at handover.

---

## 5. CAMERAS AND SENSORS (OPTIONAL IoT)

- **Node 1** has a camera that looks at the cap chute to judge color. In the shipped firmware the frame is analyzed in memory and discarded. It is not saved, uploaded or sent to the tower (verify this in the firmware you flash; the files are in `firmware/`).
- **Radio Tower** has an optional camera used only to notice whether someone is standing in front of the screen so a start-up prompt can be dismissed. It is a simple skin-tone heuristic, **not** face recognition and **not** a security control. Frames are not stored. The tower works without it: you may leave it unplugged or covered.
- The SD card logs only numbers (time, node, count, color).
- **Do:** point cameras only at the chute, post the sign in Form 20, tell families, and have IT review the firmware before it goes on a school network.
- **Do not:** add code that saves or sends images without a new privacy review.

---

## 6. RETENTION AND DELETION

| Item | Suggested rule (replace with your school's policy) |
|------|--------------------------------------------------|
| Roster and per-student data | Delete at handover or year end unless a funder or policy requires it |
| Photos and releases | Keep releases while photos are in use; remove photos if consent is withdrawn |
| Medical forms | Destroy per your records policy |
| Aggregate impact data | May be kept (no individuals) |
| Customer emails | Delete when the sale or event is complete |

**To delete a student's data:** remove the row from the roster and any copies, remove them from
exports and backups per your IT process, and check that no published sheet or page still shows them.
Families may ask what is held about their child: give them the answer from the roster and forms.

---

## 7. IF STUDENT DATA IS EXPOSED

1. Take the page, sheet or table offline (unpublish the sheet, remove the deployment).
2. Tell the Program Lead and your school's data-protection contact immediately. Follow your policy on notifying families and regulators, which may have strict deadlines.
3. Rotate every key and password that could be affected.
4. Record what happened, what was exposed, and what you changed.

---

## 8. IT REVIEW CHECKLIST (PRINT THIS FOR YOUR IT OFFICE)

☐ We have a list of every cloud tool the program uses and who approved each.
☐ No student names, photos, medical or contact details are in any published or public tool.
☐ Student codes are used in cloud tools; the code list is held in one approved place.
☐ The Supabase schema was run unchanged and the device key was set (or Supabase is not used).
☐ The leaderboard is anonymous, or names are on with consent and approval recorded.
☐ If IoT nodes are used: cameras were reviewed, signs are posted (Form 20), families were told.
☐ Network: IoT devices use a dedicated or guest network, not the staff network.
☐ Keys and passwords are stored in `secrets.h` or environment variables, not in the repo.
☐ A retention and deletion rule is written down and someone owns it.
☐ Family privacy notice (Form 15) is customized and sent.
