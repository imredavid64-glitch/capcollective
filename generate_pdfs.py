#!/usr/bin/env python3
"""
Rebuild the print-ready Cap Collective PDFs from the markdown sources.

Usage:
    python generate_pdfs.py                 # rebuild both PDFs
    python generate_pdfs.py --kit           # implementation kit only
    python generate_pdfs.py --overview      # overview only
    python generate_pdfs.py --chrome PATH   # use a specific Chrome/Edge binary

Requirements:
    - Python 3.9+
    - `markdown` (pip install markdown)  -- only used to render HTML
    - Google Chrome, Microsoft Edge, or Chromium (headless PDF printing)

No network access is required. Chrome prints a local HTML file to PDF using its
built-in `--print-to-pdf` flag, so the output matches the browser's print view.
"""

from __future__ import annotations

import argparse
import datetime as _dt
import html
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

try:
    import markdown  # type: ignore
except ImportError:  # pragma: no cover - friendly failure
    markdown = None

ROOT = Path(__file__).resolve().parent
PDF_DIR = ROOT / "pdf"
REPO_URL = "https://github.com/imredavid64-glitch/capcollective"
DOCS_URL = "https://imredavid64-glitch.github.io/capcollective"
VERSION = "v1.1.1"

# The school-facing implementation kit: START_HERE, guides 01-32 and 34, plus the
# firmware guide. Guides 00 (readiness audit) and 33 (remaining gaps / technical
# debt) are maintainer documents and are intentionally left out of the school PDF.
KIT_DOCUMENTS = [
    "START_HERE",
    *(f"{n:02d}_" for n in [*range(1, 33), 34]),
]

SKIP_PREFIXES = ("README", "CHANGELOG", "RELEASE_NOTES", "CONTRIBUTING",
                 "CONTRIBUTORS", "CODE_OF_CONDUCT", "SECURITY",
                 "CAP_COLLECTIVE_SCHOOL_KIT_MASTER_PLAN", "email_")

# Candidate browser executables, checked in order. Override with --chrome or
# the CHROME_PATH environment variable.
CHROME_CANDIDATES = [
    r"C:\Program Files\Google\Chrome\Application\chrome.exe",
    r"C:\Program Files (x86)\Google\Chrome\Application\chrome.exe",
    r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe",
    r"C:\Program Files\Microsoft\Edge\Application\msedge.exe",
    "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome",
    "/Applications/Microsoft Edge.app/Contents/MacOS/Microsoft Edge",
    "/usr/bin/google-chrome",
    "/usr/bin/google-chrome-stable",
    "/usr/bin/chromium",
    "/usr/bin/chromium-browser",
    "/usr/bin/microsoft-edge",
]

MD_EXTENSIONS = [
    "extra",
    "tables",
    "fenced_code",
    "sane_lists",
    "attr_list",
    "toc",
    "nl2br",
]

CSS = """
@page {
  size: Letter;
  margin: 18mm 16mm 18mm 16mm;
}
* { box-sizing: border-box; }
html { -webkit-print-color-adjust: exact; print-color-adjust: exact; }
body {
  font-family: "Segoe UI", -apple-system, BlinkMacSystemFont, "Helvetica Neue",
    Arial, "Noto Sans", sans-serif;
  font-size: 10.5pt;
  line-height: 1.45;
  color: #1f2933;
  margin: 0;
}
h1, h2, h3, h4 {
  font-family: "Segoe UI Semibold", "Segoe UI", Arial, sans-serif;
  color: #14532d;
  line-height: 1.2;
  page-break-after: avoid;
}
h1 { font-size: 22pt; margin: 0 0 8pt; }
h2 { font-size: 15pt; margin: 18pt 0 6pt; border-bottom: 1.5pt solid #e5e7eb;
     padding-bottom: 3pt; }
h3 { font-size: 12pt; margin: 12pt 0 4pt; }
h4 { font-size: 10.5pt; margin: 10pt 0 3pt; }
p { margin: 0 0 6pt; }
a { color: #15803d; text-decoration: none; }
code, pre {
  font-family: "Cascadia Mono", Consolas, "SFMono-Regular", Menlo, monospace;
  font-size: 8.5pt;
}
code { background: #f3f4f6; padding: 1pt 3pt; border-radius: 3pt; }
pre {
  background: #f8fafc;
  border: 1pt solid #e5e7eb;
  border-radius: 4pt;
  padding: 8pt;
  white-space: pre-wrap;
  word-break: break-word;
  page-break-inside: avoid;
}
pre code { background: transparent; padding: 0; }
blockquote {
  border-left: 3pt solid #86efac;
  background: #f0fdf4;
  margin: 8pt 0;
  padding: 6pt 10pt;
  color: #14532d;
}
table {
  border-collapse: collapse;
  width: 100%;
  margin: 8pt 0 10pt;
  font-size: 8.8pt;
  page-break-inside: auto;
}
th, td {
  border: 0.75pt solid #d1d5db;
  padding: 3.5pt 5pt;
  text-align: left;
  vertical-align: top;
}
th { background: #ecfdf5; color: #14532d; }
tr { page-break-inside: avoid; }
ul, ol { margin: 0 0 6pt; padding-left: 16pt; }
li { margin: 1.5pt 0; }
hr { border: 0; border-top: 0.75pt solid #e5e7eb; margin: 12pt 0; }
img { max-width: 100%; }

/* Cover */
.cover {
  height: 245mm;
  display: flex;
  flex-direction: column;
  justify-content: center;
  text-align: center;
  page-break-after: always;
}
.cover .mark {
  width: 22mm; height: 22mm; border-radius: 6mm;
  background: #15803d; color: #fff; margin: 0 auto 10mm;
  display: flex; align-items: center; justify-content: center;
  font-size: 30pt; font-weight: 700;
}
.cover h1 { font-size: 34pt; margin: 0 0 4mm; color: #14532d; }
.cover .sub {
  font-size: 14pt; color: #4b5563; max-width: 140mm; margin: 0 auto 10mm;
}
.cover .meta { font-size: 10pt; color: #6b7280; line-height: 1.7; }
.cover .meta strong { color: #14532d; }

/* Table of contents */
.toc { page-break-after: always; }
.toc h1 { border-bottom: 2pt solid #15803d; padding-bottom: 4pt; }
.toc ol { font-size: 10pt; padding-left: 18pt; }
.toc li { margin: 3pt 0; }
.toc .src { color: #9ca3af; font-size: 8pt; }

.doc { page-break-before: always; }
.doc:first-of-type { page-break-before: auto; }
.source-note {
  font-size: 8pt; color: #9ca3af; border-top: 0.75pt solid #e5e7eb;
  margin-top: 18pt; padding-top: 4pt;
}
"""


def find_chrome(explicit: str | None = None) -> str:
    """Locate a Chrome/Edge/Chromium executable."""
    candidates = []
    if explicit:
        candidates.append(explicit)
    env = os.environ.get("CHROME_PATH")
    if env:
        candidates.append(env)
    candidates.extend(CHROME_CANDIDATES)
    for candidate in candidates:
        if candidate and Path(candidate).exists():
            return candidate
    for name in ("chrome", "google-chrome", "chromium", "chromium-browser", "msedge"):
        found = shutil.which(name)
        if found:
            return found
    raise SystemExit(
        "Could not find Chrome/Edge/Chromium.\n"
        "Install one, or pass its path: python generate_pdfs.py --chrome \"C:\\path\\to\\chrome.exe\"\n"
        "You can also set the CHROME_PATH environment variable."
    )


def read_text(path: Path) -> str:
    return path.read_text(encoding="utf-8", errors="replace")


def strip_frontmatter(text: str) -> str:
    if text.startswith("---"):
        end = text.find("\n---", 3)
        if end != -1:
            return text[end + 4:].lstrip("\n")
    return text


def absolutize_links(text: str) -> str:
    """Rewrite repo-relative links to absolute GitHub URLs so the PDF works
    offline. Anchors and absolute URLs are left alone."""
    def repl(match: re.Match[str]) -> str:
        target = match.group(1)
        if re.match(r"^(?:[a-z]+:|#|//)", target, re.IGNORECASE):
            return match.group(0)
        clean = target.split("#", 1)[0]
        if not clean:
            return match.group(0)
        return f"]({REPO_URL}/blob/master/{clean.lstrip('./')})"

    return re.sub(r"\]\(([^)\s]+)\)", repl, text)


def render_markdown(path: Path) -> str:
    if markdown is None:
        raise SystemExit("The 'markdown' package is required: pip install markdown")
    raw = strip_frontmatter(read_text(path))
    raw = absolutize_links(raw)
    return markdown.markdown(raw, extensions=MD_EXTENSIONS, output_format="html5")


def document_title(path: Path, rendered: str) -> str:
    match = re.search(r"<h1[^>]*>(.*?)</h1>", rendered, re.DOTALL)
    if match:
        return re.sub(r"<[^>]+>", "", match.group(1)).strip()
    return path.stem.replace("_", " ").title()


def cover_html(title: str, subtitle: str, extra_meta: str = "") -> str:
    today = _dt.date.today().isoformat()
    return f"""
    <section class="cover">
      <div class="mark">CC</div>
      <h1>{html.escape(title)}</h1>
      <p class="sub">{html.escape(subtitle)}</p>
      <p class="meta">
        <strong>Version {html.escape(VERSION)}</strong> &middot; {today}<br>
        {html.escape(REPO_URL)}<br>
        Documentation: {html.escape(DOCS_URL)}<br>
        Content: CC BY-SA 4.0 &middot; Code: MIT &middot; Hardware: CERN-OHL-S v2
      </p>
      {extra_meta}
    </section>
    """


def page_html(title: str, subtitle: str, sections: list[tuple[str, str, Path]], cover_extra: str = "") -> str:
    """section = (title, rendered_html, source_path)"""
    toc_items = "\n".join(
        f'<li><a href="#doc-{i}">{html.escape(section_title)}</a> '
        f'<span class="src">{html.escape(source.name)}</span></li>'
        for i, (section_title, _html, source) in enumerate(sections, 1)
    )
    body = []
    for i, (section_title, section_html, source) in enumerate(sections, 1):
        body.append(
            f'<section class="doc" id="doc-{i}">\n{section_html}\n'
            f'<p class="source-note">Source: {html.escape(source.name)}</p>\n</section>'
        )
    return f"""<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<title>{html.escape(title)}</title>
<style>{CSS}</style>
</head>
<body>
{cover_html(title, subtitle, cover_extra)}
<section class="toc">
  <h1>Contents</h1>
  <ol>
  {toc_items}
  </ol>
  <p class="source-note">
    Generated from the markdown sources in the Cap Collective repository.
    Links in this PDF point to their GitHub or docs-site equivalents.
  </p>
</section>
{''.join(body)}
</body>
</html>
"""


def print_to_pdf(chrome: str, html_path: Path, pdf_path: Path) -> None:
    pdf_path.parent.mkdir(parents=True, exist_ok=True)
    if pdf_path.exists():
        pdf_path.unlink()
    cmd = [
        chrome,
        "--headless=new",
        "--disable-gpu",
        "--no-sandbox",
        "--disable-dev-shm-usage",
        "--no-pdf-header-footer",
        "--run-all-compositor-stages-before-draw",
        "--virtual-time-budget=15000",
        f"--print-to-pdf={pdf_path}",
        html_path.resolve().as_uri(),
    ]
    result = subprocess.run(cmd, capture_output=True, text=True, timeout=180)
    if not pdf_path.exists():
        raise SystemExit(
            "Chrome did not produce a PDF.\n"
            f"Exit code: {result.returncode}\n"
            f"stdout: {result.stdout[-2000:]}\n"
            f"stderr: {result.stderr[-2000:]}"
        )
    size_mb = pdf_path.stat().st_size / (1024 * 1024)
    print(f"  wrote {pdf_path.relative_to(ROOT)} ({size_mb:.2f} MB)")


def kit_sections() -> list[tuple[str, str, Path]]:
    paths = []
    for prefix in KIT_DOCUMENTS:
        matches = sorted(ROOT.glob(f"{prefix}*.md"))
        matches = [p for p in matches if not p.name.startswith(SKIP_PREFIXES)]
        if matches:
            paths.append(matches[0])
    firmware_guide = ROOT / "FIRMWARE_AND_IOT_GUIDE.md"
    if firmware_guide.exists():
        paths.append(firmware_guide)

    seen: set[str] = set()
    sections = []
    for path in paths:
        if path.name in seen:
            continue
        seen.add(path.name)
        rendered = render_markdown(path)
        sections.append((document_title(path, rendered), rendered, path))
    return sections


def overview_sections() -> list[tuple[str, str, Path]]:
    path = ROOT / "OVERVIEW.md"
    if not path.exists():
        raise SystemExit("OVERVIEW.md not found")
    rendered = render_markdown(path)
    return [(document_title(path, rendered), rendered, path)]


def build(name: str, display_title: str, sections, subtitle: str, chrome: str) -> None:
    html_doc = page_html(display_title, subtitle, sections)
    PDF_DIR.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="capcollective-pdf-") as tmp:
        html_path = Path(tmp) / "book.html"
        html_path.write_text(html_doc, encoding="utf-8")
        print(f"Rendering {display_title}...")
        print_to_pdf(chrome, html_path, PDF_DIR / f"{name}.pdf")


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Rebuild the Cap Collective PDFs.")
    parser.add_argument("--kit", action="store_true", help="build only the implementation kit")
    parser.add_argument("--overview", action="store_true", help="build only the overview")
    parser.add_argument("--chrome", help="path to Chrome/Edge/Chromium")
    args = parser.parse_args(argv)

    do_kit = args.kit or not (args.kit or args.overview)
    do_overview = args.overview or not (args.kit or args.overview)

    chrome = find_chrome(args.chrome)

    if do_overview:
        build(
            "CapCollective_Overview",
            "Cap Collective — Program Overview",
            overview_sections(),
            "A student-led circular recycling program for schools: collect bottle caps, "
            "process them into products, and fund the school garden.",
            chrome,
        )

    if do_kit:
        build(
            "CapCollective_Implementation_Kit",
            "Cap Collective — School Implementation Kit",
            kit_sections(),
            "The complete, ready-to-use system for launching a student-led bottle cap "
            "recycling and circular manufacturing program in any school.",
            chrome,
        )

    print("Done.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
