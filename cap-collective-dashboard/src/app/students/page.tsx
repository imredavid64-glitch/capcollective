import { DataSourceBanner, Leaderboard } from '@/components/dashboard';
import { Card, CardHeader, CardTitle, CardContent } from '@/components/ui/Card';
import { fetchDashboardData } from '@/lib/data';
import { ExternalLink } from 'lucide-react';

export const dynamic = 'force-dynamic';

const DOCS_BASE = 'https://imredavid64-glitch.github.io/capcollective';

export const metadata = {
  title: 'Student Leaderboard',
  description: 'Student participation and cap collection rankings for the Cap Collective program.',
};

const ROLES = [
  'Collection Captain',
  'Wash Station Lead',
  'Shredder Operator',
  'Press Operator',
  'Design Engineer',
  'Data Analyst',
  'Business Manager',
];

export default async function StudentsPage() {
  const data = await fetchDashboardData();

  return (
    <div className="mx-auto max-w-7xl px-4 sm:px-6 lg:px-8 py-8 sm:py-12">
      <div className="mb-8">
        <h1 className="text-3xl sm:text-4xl font-display font-bold text-gray-900 tracking-tight">Students</h1>
        <p className="mt-2 text-lg text-gray-600 max-w-2xl">
          Participation, logged hours, and caps collected. Roles rotate each quarter so every student can lead. Student names are hidden by default to protect privacy.
        </p>
      </div>

      <DataSourceBanner dataSource={data.dataSource} />

      <div className="grid gap-6 lg:grid-cols-3 mb-8">
        <div className="lg:col-span-2">
          <Leaderboard
            data={data.leaderboard}
            title="Top Student Collectors"
            description="Ranked by caps collected this semester (anonymous unless your school opts in to showing names)"
            maxEntries={10}
            showHours
          />
        </div>
        <Card variant="outlined" padding="md">
          <CardHeader>
            <CardTitle className="text-lg">Rotating Roles</CardTitle>
          </CardHeader>
          <CardContent>
            <ul className="space-y-2 text-sm text-gray-700">
              {ROLES.map((role) => (
                <li key={role} className="flex items-start gap-2">
                  <span className="mt-1.5 h-1.5 w-1.5 rounded-full bg-cap-500" />
                  {role}
                </li>
              ))}
            </ul>
            <a
              href={`${DOCS_BASE}/implementation/student-roles/`}
              className="mt-4 inline-flex items-center gap-1.5 text-cap-700 hover:text-cap-800 underline text-sm"
              target="_blank"
              rel="noopener noreferrer"
            >
              <ExternalLink className="h-4 w-4" /> Role cards & scheduling guide
            </a>
          </CardContent>
        </Card>
      </div>
    </div>
  );
}
