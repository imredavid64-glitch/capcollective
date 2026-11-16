---
title: Security Policy
---

# Security Policy

## Supported Versions

We take security seriously. The following versions of Cap Collective are currently supported with security updates:

| Version | Supported          |
| ------- | ------------------ |
| 1.x.x   | ✅ Yes             |
| < 1.0   | ❌ No              |

## Reporting a Vulnerability

**Please do NOT report security vulnerabilities through public GitHub issues.**

Instead, please report them via email to **davidimrekatai@gmail.com** (or through GitHub's private vulnerability reporting).

### What to Include

Please include as much information as possible:

- Type of issue (e.g., buffer overflow, SQL injection, XSS, authentication bypass)
- Full paths of source file(s) related to the manifestation of the issue
- The location of the affected source code (tag/branch/commit or direct URL)
- Any special configuration required to reproduce the issue
- Step-by-step instructions to reproduce the issue
- Proof-of-concept or exploit code (if possible)
- Impact of the issue, including how an attacker might exploit it

### Response Timeline

Cap Collective is maintained by volunteers, so these are targets, not guarantees:

- **Acknowledgment**: Within about 7 days
- **Initial Assessment**: Within about 14 days
- **Fix Development**: Varies by complexity
- **Disclosure Coordination**: We will coordinate with you on disclosure timing

## Security Considerations for Schools

Cap Collective is a set of open-source documents, templates and example code. **It is not a certified or audited product, and nothing in this kit is a statement that your deployment complies with FERPA, COPPA, GDPR, UK GDPR or any other law.** Compliance depends on how your school configures the tools and which agreements it signs with each service provider. Have your school's IT or data-protection officer review your setup first. See `34_DATA_PRIVACY_AND_STUDENT_DATA_GUIDE.md`.

### Student Data Privacy
- The kit is designed so that no student names need to leave the school: use student codes (for example `S-014`) in any cloud sheet or database.
- Google Sheets and Supabase are third-party services. Your school is responsible for approving them and for any data-processing agreement they require.
- A published or link-shared Google Sheet can be read by anyone who has the link. Never put names, photos, emails or other personal data in a sheet that is published.
- In the Supabase schema, only aggregate tables (`cap_counts`, `impact_metrics`) are publicly readable. The `students`, `sales`, `collection_events` and `finances` tables have no public access. Do not add any.
- Sensor data is anonymous (node IDs and counts only). Node 1 has a camera used only to judge cap color: it does not store or upload images (verify this in the firmware you flash), and your school should still tell families it is there.

### IoT Device Security
- ESP-NOW traffic between nodes is **not encrypted** by default. Anyone with an ESP32 nearby could read or spoof it. Only cap counts are sent.
- The Radio Tower is the only device that connects to Wi-Fi and Supabase. It writes with the public anon key plus a shared device key that the database policy checks, so the public anon key alone cannot add data.
- Wi-Fi credentials and keys are stored in `secrets.h` in the device firmware (readable by anyone with physical access). Use a dedicated Wi-Fi network or guest VLAN, rotate credentials each deployment, and never put the Supabase `service_role` key on a device.
- Firmware OTA updates are not implemented (physical access is required to update).

### Dashboard Security
- The Next.js dashboard reads a published Google Sheet and runs in demo mode with sample data if no sheet is configured. It does not query Supabase.
- Hosting on Vercel/Netlify enforces HTTPS, but the dashboard has no login. Treat everything it shows as public.
- Keep keys in environment variables, never in the repository.
- No authentication by default: add a login before showing anything non-public or running multi-school deployments.

### Physical Safety (Not Cybersecurity)
See `04_SAFETY_SOPS_AND_RISK_ASSESSMENT.md` for:
- Machine operation safety
- Ventilation requirements
- PPE requirements
- Emergency procedures
- Temperature limits (never exceed 200°C)

## Dependency Security

We use automated tools to monitor dependencies:

- **GitHub Dependabot** - Automated PRs for vulnerable dependencies
- **npm audit** - Run in CI for dashboard dependencies
- **PlatformIO** - Checks firmware library vulnerabilities

To audit locally:
```bash
# Dashboard
cd cap-collective-dashboard
npm audit

# Firmware (PlatformIO)
cd firmware/node1_cap_counter
pio lib list --outdated
```

## Disclosure Policy

When a security vulnerability is confirmed, we will:

1. Develop and test a fix
2. Prepare a security advisory
3. Release a patch version
4. Publicly disclose after users have time to update (typically 30 days)
5. Credit the reporter (unless they request anonymity)

## Safe Harbor

We support safe harbor for security researchers who:

- Make a good faith effort to avoid privacy violations, destruction of data, and interruption of services
- Only interact with accounts you own or with explicit permission
- Do not exploit vulnerabilities beyond what's needed to prove concept
- Report findings promptly through our security email

---

**For immediate safety concerns (fire, injury, chemical exposure), contact local emergency services first.**
