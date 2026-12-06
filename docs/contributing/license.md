# License

Cap Collective uses **three licenses**, one for each kind of work. The same information is in
the `LICENSE` file at the root of the repository, and each license has its own file.

| Work | License | File |
|------|---------|------|
| Code, firmware, dashboard, scripts, configuration | **MIT** | `LICENSE-CODE` |
| Guides, curriculum, forms, spreadsheets, PDFs, slides, documentation | **CC BY-SA 4.0** | `LICENSE-CONTENT` |
| CAD files, mold and press designs, other hardware designs | **CERN-OHL-S v2** | `LICENSE-HARDWARE` |

Each license file lists exactly what it covers. A file that is not listed falls under the
license of its folder: `cad/` is hardware, `firmware/`, `web/`, `cap-collective-dashboard/`
and `resources/` are code, and everything else is content.

## What this means for a school

- You can use, copy, modify and share the kit, including the documents, forms, code and CAD
  files, for any purpose, including selling products your students make.
- **Attribution:** keep the copyright notice and say where the material came from.
- **Share-alike:** the content (CC BY-SA 4.0) and hardware (CERN-OHL-S v2) licenses require
  that if you *distribute* an improved or adapted version, you share it under the same
  license. You do not have to share how you run your program, your customer lists or your
  business model.
- The kit comes with **no warranty**. See the safety and privacy notes below.

The licenses are separate. If you combine content, code and hardware designs in one package,
follow each license for the files it covers, and ask a lawyer if you are unsure.

## Safety, privacy and professional review

- The safety procedures, ventilation and temperature figures, forms, privacy guidance and
  CAD designs are starting points written by the kit's authors. They are **not** professionally
  reviewed and **not** legal, safety or engineering advice. Have your school's safety lead,
  legal or risk office, IT or data-protection officer and insurer review them before use.
  Build and operate machines at your own risk and follow your local regulations.
- Nothing in this kit certifies that your use complies with any privacy law. See
  `34_DATA_PRIVACY_AND_STUDENT_DATA_GUIDE.md`.

## Name and branding

"Cap Collective" is the name of this open-source program. No trademark registration is claimed.
Please do not imply that your school's program is endorsed by the original authors unless
they have agreed to it.

## Third-party software and material

The dashboard and firmware depend on open-source packages, each under its own license
(for example Next.js, React and Tailwind CSS are MIT; the Arduino ESP32 core is LGPL-2.1;
the Adafruit libraries are BSD). Check each package's license, using `npm ls` and the
PlatformIO library list, before you redistribute a build.

Reference documents and other material that were not written for this project keep their
own licenses and are not covered by the three licenses above.
