import { Card, CardHeader, CardTitle, CardContent, CardDescription } from '@/components/ui/Card';
import { ExternalLink, Github } from 'lucide-react';

const DOCS_BASE = 'https://imredavid64-glitch.github.io/capcollective';
const REPO_URL = 'https://github.com/imredavid64-glitch/capcollective';
const EMAIL = 'davidimrekatai@gmail.com';

export const metadata = {
  title: 'Get Started',
  description: 'Bring the Cap Collective circular economy program to your school.',
};

const STEPS = [
  {
    title: '1. Read the overview and readiness audit',
    body: 'Understand the 5-step process, budget tiers, and what a realistic launch looks like.',
    links: [
      { label: 'Program overview', href: `${DOCS_BASE}/program/overview/` },
      { label: 'Readiness audit', href: `${DOCS_BASE}/getting-started/readiness-audit/` },
    ],
  },
  {
    title: '2. Get approval and funding',
    body: 'Use the admin checklist, school buy-in playbook, and grant templates. Start at the Core tier if budget is tight.',
    links: [
      { label: 'Admin checklist', href: `${DOCS_BASE}/getting-started/admin-checklist/` },
      { label: 'Grant templates', href: `${DOCS_BASE}/business/grants/` },
    ],
  },
  {
    title: '3. Set up safety and training',
    body: 'No certification means no machine access. Complete the SOPs, risk register, quizzes, and practical demos first.',
    links: [
      { label: 'Safety SOPs', href: `${DOCS_BASE}/program/safety/` },
      { label: 'Certification pack', href: `${DOCS_BASE}/curriculum/certification/` },
    ],
  },
  {
    title: '4. Build the Command Center and dashboard',
    body: 'Import the CSV templates into a Google Sheet, then connect this dashboard with the environment variables in Settings.',
    links: [
      { label: 'Command Center setup', href: `${DOCS_BASE}/implementation/command-center/` },
      { label: 'Dashboard settings', href: '/settings' },
    ],
  },
  {
    title: '5. Collect, process, and sell',
    body: 'Follow the teacher guide and lesson plans. Rotate student roles each quarter and publish an impact report each semester.',
    links: [
      { label: 'Teacher guide', href: `${DOCS_BASE}/implementation/teacher-guide/` },
      { label: 'Lesson plans', href: `${DOCS_BASE}/curriculum/lesson-plans/` },
    ],
  },
];

const TIERS = [
  { name: 'Core', cost: '$500–1,000', best: 'Primary schools, clubs, pilots' },
  { name: 'FabLab', cost: '$2,500–5,000', best: 'Middle/high school makerspaces' },
  { name: 'Center', cost: '$10,000+', best: 'Technical schools and district hubs' },
];

export default function GetStartedPage() {
  return (
    <div className="mx-auto max-w-5xl px-4 sm:px-6 lg:px-8 py-8 sm:py-12">
      <div className="mb-8">
        <h1 className="text-3xl sm:text-4xl font-display font-bold text-gray-900 tracking-tight">
          Bring Cap Collective to your school
        </h1>
        <p className="mt-2 text-lg text-gray-600 max-w-2xl">
          The kit is free and open source. Everything below is a document in this repository or on the docs site.
        </p>
      </div>

      <div className="space-y-4 mb-10">
        {STEPS.map((step) => (
          <Card key={step.title} variant="outlined" padding="md">
            <CardHeader>
              <CardTitle className="text-lg">{step.title}</CardTitle>
              <CardDescription>{step.body}</CardDescription>
            </CardHeader>
            <CardContent className="flex flex-wrap gap-4 text-sm">
              {step.links.map((link) =>
                link.href.startsWith('/') ? (
                  <a key={link.label} href={link.href} className="text-cap-700 hover:text-cap-800 underline">
                    {link.label}
                  </a>
                ) : (
                  <a
                    key={link.label}
                    href={link.href}
                    className="inline-flex items-center gap-1.5 text-cap-700 hover:text-cap-800 underline"
                    target="_blank"
                    rel="noopener noreferrer"
                  >
                    <ExternalLink className="h-4 w-4" /> {link.label}
                  </a>
                )
              )}
            </CardContent>
          </Card>
        ))}
      </div>

      <Card variant="outlined" padding="md" className="mb-8">
        <CardHeader>
          <CardTitle className="text-lg">Budget Tiers</CardTitle>
          <CardDescription>Pick the smallest tier that can run safely, then grow.</CardDescription>
        </CardHeader>
        <CardContent className="overflow-x-auto">
          <table className="w-full text-sm">
            <thead>
              <tr className="text-left text-gray-500 border-b border-gray-200">
                <th className="py-2 pr-4 font-medium">Tier</th>
                <th className="py-2 pr-4 font-medium">Cost</th>
                <th className="py-2 font-medium">Best for</th>
              </tr>
            </thead>
            <tbody>
              {TIERS.map((tier) => (
                <tr key={tier.name} className="border-b border-gray-100 last:border-0">
                  <td className="py-2 pr-4 font-medium text-gray-900">{tier.name}</td>
                  <td className="py-2 pr-4 text-gray-700">{tier.cost}</td>
                  <td className="py-2 text-gray-600">{tier.best}</td>
                </tr>
              ))}
            </tbody>
          </table>
        </CardContent>
      </Card>

      <div className="flex flex-wrap gap-4 text-sm">
        <a
          href={REPO_URL}
          className="inline-flex items-center gap-1.5 text-cap-700 hover:text-cap-800 underline"
          target="_blank"
          rel="noopener noreferrer"
        >
          <Github className="h-4 w-4" /> Get the kit on GitHub
        </a>
        <a href={`mailto:${EMAIL}`} className="text-cap-700 hover:text-cap-800 underline">
          Email {EMAIL}
        </a>
      </div>
    </div>
  );
}
