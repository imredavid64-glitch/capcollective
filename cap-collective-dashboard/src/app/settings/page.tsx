import { Card, CardHeader, CardTitle, CardContent, CardDescription } from '@/components/ui/Card';
import { Badge } from '@/components/ui/Badge';
import { fetchDashboardData } from '@/lib/data';
import { ExternalLink } from 'lucide-react';

export const dynamic = 'force-dynamic';

const DOCS_BASE = 'https://imredavid64-glitch.github.io/capcollective';
const REPO_URL = 'https://github.com/imredavid64-glitch/capcollective';
const EMAIL = 'davidimrekatai@gmail.com';

export const metadata = {
  title: 'Settings',
  description: 'Connect the dashboard to your own Google Sheet or Supabase project.',
};

const ENV_VARS = [
  ['NEXT_PUBLIC_SHEETS_ID', 'Google Sheet ID from the sheet URL'],
  ['NEXT_PUBLIC_GID_IMPACT', 'Tab gid for the Impact Dashboard tab'],
  ['NEXT_PUBLIC_GID_COLLECTION', 'Tab gid for the Collection Tracker'],
  ['NEXT_PUBLIC_GID_PRODUCTS', 'Tab gid for Product Inventory'],
  ['NEXT_PUBLIC_GID_ROLES', 'Tab gid for Student Roles'],
  ['NEXT_PUBLIC_GID_SENSORS', 'Tab gid for Sensor Data Log'],
  ['NEXT_PUBLIC_SITE_URL', 'Public URL of the deployed dashboard'],
];

export default async function SettingsPage() {
  const data = await fetchDashboardData();

  return (
    <div className="mx-auto max-w-5xl px-4 sm:px-6 lg:px-8 py-8 sm:py-12">
      <div className="mb-8">
        <h1 className="text-3xl sm:text-4xl font-display font-bold text-gray-900 tracking-tight">Settings</h1>
        <p className="mt-2 text-lg text-gray-600">
          This dashboard has no database of its own. It reads a published Google Sheet at build/request time.
        </p>
      </div>

      <Card variant="outlined" padding="md" className="mb-8">
        <CardHeader>
          <CardTitle className="text-lg">Connection Status</CardTitle>
          <CardDescription>Determined from the last data fetch</CardDescription>
        </CardHeader>
        <CardContent className="space-y-2 text-sm">
          <div className="flex items-center gap-2">
            <Badge variant={data.dataSource === 'live' ? 'success' : 'warning'} dot>
              {data.dataSource === 'live' ? 'Connected to Google Sheets' : 'Not connected — sample data'}
            </Badge>
          </div>
          <p className="text-gray-600">
            {data.dataSource === 'live'
              ? 'The impact tab loaded successfully.'
              : 'Set the environment variables below, then redeploy. Until then every page shows bundled sample data.'}
          </p>
        </CardContent>
      </Card>

      <Card variant="outlined" padding="md" className="mb-8">
        <CardHeader>
          <CardTitle className="text-lg">Environment Variables</CardTitle>
          <CardDescription>Configure these in Vercel, Netlify, or your local .env.local</CardDescription>
        </CardHeader>
        <CardContent className="overflow-x-auto">
          <table className="w-full text-sm">
            <thead>
              <tr className="text-left text-gray-500 border-b border-gray-200">
                <th className="py-2 pr-4 font-medium">Variable</th>
                <th className="py-2 font-medium">Purpose</th>
              </tr>
            </thead>
            <tbody>
              {ENV_VARS.map(([name, purpose]) => (
                <tr key={name} className="border-b border-gray-100 last:border-0">
                  <td className="py-2 pr-4 font-mono text-xs text-gray-800">{name}</td>
                  <td className="py-2 text-gray-600">{purpose}</td>
                </tr>
              ))}
            </tbody>
          </table>
          <p className="mt-4 text-xs text-gray-500">
            Never commit real keys. This repo ships placeholders and a <code>.env.example</code>.
          </p>
        </CardContent>
      </Card>

      <Card variant="outlined" padding="md">
        <CardHeader>
          <CardTitle className="text-lg">Need help?</CardTitle>
        </CardHeader>
        <CardContent className="space-y-2 text-sm">
          <a
            href={`${DOCS_BASE}/technical/dashboard/`}
            className="inline-flex items-center gap-1.5 text-cap-700 hover:text-cap-800 underline"
            target="_blank"
            rel="noopener noreferrer"
          >
            <ExternalLink className="h-4 w-4" /> Dashboard deployment guide
          </a>
          <br />
          <a
            href={`${REPO_URL}/issues`}
            className="inline-flex items-center gap-1.5 text-cap-700 hover:text-cap-800 underline"
            target="_blank"
            rel="noopener noreferrer"
          >
            <ExternalLink className="h-4 w-4" /> Ask a question on GitHub Issues
          </a>
          <p className="text-gray-600 pt-2">
            Or email <a href={`mailto:${EMAIL}`} className="underline">{EMAIL}</a>.
          </p>
        </CardContent>
      </Card>
    </div>
  );
}
