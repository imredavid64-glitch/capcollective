# Cap Collective — School Implementation Kit

> **"The distance between an idea and its impact is the bridge we build today."**

Welcome to the **Cap Collective** documentation. This is a complete, open-source K-12 circular economy program where students collect HDPE bottle caps, process them into flakes, and manufacture valuable products — all while learning STEM, entrepreneurship, and environmental stewardship.

---

> **Only have an hour?** Read [Start Here (60 Minutes)](start-here.md). **Status:** the safety procedures, forms and privacy guidance are drafts that have not been reviewed by a safety professional, insurer or lawyer. Get that review before any student uses a heated or powered machine. Impact figures are planning targets, not measured results.

---

## 🎯 What Is Cap Collective?

Cap Collective is a **student-led circular recycling program** that captures discarded plastic bottle caps and transforms them into useful products (coasters, keychains, organizers, tiles) while funding school gardens and grants.

**The Problem:** Only ~3% of bottle caps are recycled globally. They're too small for industrial sorting machines — they fall through the cracks.

**The Solution:** Source separation at school + micro-manufacturing = high-value products + measurable impact + standards-aligned curriculum.

---

## 🚀 Quick Start

### For Administrators
1. Read the [Implementation Readiness Audit](getting-started/readiness-audit.md)
2. Review the [Admin Quick-Start Checklist](getting-started/admin-checklist.md)
3. Watch the [Launch Deck](https://github.com/imredavid64-glitch/capcollective/blob/main/01_LAUNCH_DECK_PRESENTATION.md)
4. Choose your [Budget Tier](getting-started/budget-tiers.md)
5. Sign the Safety MOU and approve procurement

### For Teachers
1. Start with the [Teacher Implementation Guide](implementation/teacher-guide.md) (Chapters 1-4)
2. Complete [Safety Certification](program/safety.md)
3. Set up the [Command Center](implementation/command-center.md)
4. Deploy the [Live Dashboard](technical/dashboard.md)
5. Print [Resources](resources/printables.md) and [Forms](resources/forms.md)
6. Map lessons using [Standards Alignment](curriculum/standards.md)

### For Students
1. Read [Role Cards](implementation/student-roles.md) and apply
2. Complete [Safety Certification](curriculum/certification.md)
3. Start collecting! Use [Worksheets](curriculum/worksheets.md)
4. Track progress on the [Student Leaderboard](technical/dashboard.md) (self-hosted dashboard)

---

## 📦 What's in the Kit?

| Component | Description | Format |
|-----------|-------------|--------|
| **Launch Deck** | 30-slide presentation (3 audience tracks) | Markdown / PPTX |
| **Teacher Guide** | 8-chapter playbook (~50 pages) | Markdown |
| **Command Center** | 8-tab Google Sheets workbook | Markdown + CSV |
| **Safety SOPs** | Machine procedures + risk register | Markdown |
| **Lesson Plans** | 12 lessons across 4 grade bands | Markdown |
| **Student Worksheets** | Printable fill-in sheets | Markdown |
| **Grant Templates** | 4 grants + 5 outreach scripts | Markdown |
| **CAD Designs** | Collection box, coaster frame, keychain mold | OpenSCAD |
| **Firmware** | ESP32-S3 CAM, ESP32, Radio Tower | Arduino/PlatformIO |
| **Dashboard** | Next.js dashboard (Google Sheets adapter + demo mode) | TypeScript/React |

---

## 🎓 Grade-Band Programs

| Grade Band | Program Name | Focus | Key Activities |
|------------|--------------|-------|----------------|
| **K-2** | Cap Detectives | Observation, sorting, storytelling | Cap hunts, color sorting, decorate coasters |
| **3-5** | Cap Engineers | Measurement, building, basic design | Build boxes, wash caps, watch teacher demos, Tinkercad |
| **6-8** | Cap Innovators | Data, sensors, entrepreneurship | Arduino programming, Fusion 360, business plan |
| **9-12** | Cap Systems Designers | Systems engineering, LCA, policy, scale | Python analysis, CNC molds, grant writing, B2B |

---

## 💰 Three Budget Tiers

| Tier | Cost | Equipment | Best For |
|------|------|-----------|----------|
| **Core** | $500–$1,000 | Budget heat press, hand tools, PPE, DIY boxes, bought-in flake | Primary schools, clubs, pilots |
| **FabLab** | $2,500–$5,000 | Auto-open press, 3D printer, Arduino sensors, plastic-rated shredder, basic CNC | Middle/High, makerspaces |
| **Center** | $10,000+ | Premium press, injection molder, Trotec laser, precision molds, ventilation | Tech schools, district hubs |

---

## 🛡️ Safety First

- **No certification = no machine access**
- **Max temperature: 200°C** (never exceeded)
- **Ventilation mandatory** (100+ CFM) for all heating
- **PPE required** per station (goggles, heat gloves, respirator, apron)
- **1 certified adult per 4 students** at machines

See [Safety Documentation](program/safety.md) for complete SOPs.

---

## 📊 Measurable Impact (Per Semester)

| Metric | Target |
|--------|--------|
| Caps Collected | 10,000+ |
| Plastic Diverted | 35+ kg |
| CO₂e Avoided | 65+ kg |
| Product Revenue | $500+ |
| Student Participation | 80% |

---

## 🌐 Links

- **Documentation:** [https://imredavid64-glitch.github.io/capcollective](https://imredavid64-glitch.github.io/capcollective)
- **Dashboard:** self-host `cap-collective-dashboard/` (this kit has no public deployment)
- **GitHub:** [github.com/imredavid64-glitch/capcollective](https://github.com/imredavid64-glitch/capcollective)
- **Discord Community:** [discord.gg/MpYwN3Kyg](https://discord.gg/MpYwN3Kyg)
- **Build Guide (PDF):** the Instructables 12-step PDF in the repository root

---

## 🤝 Contributing

We welcome contributions! See our [Contribution Guide](contributing/guide.md) for details on:
- Documentation improvements
- CAD design enhancements
- Firmware features
- Dashboard development
- Curriculum additions
- Translations

---

## 📄 License

Code is **MIT**, content is **CC BY-SA 4.0**, and hardware designs are **CERN-OHL-S v2**. All three are free to use, modify, and share for any school. See [License](contributing/license.md) for details.

---

## 🙏 Acknowledgments

Built by educators, makers, and students worldwide. Special thanks to the open-source community and every teacher and student who sends feedback.

**Join the Bridge. Create the Impact.** 🌉♻️
