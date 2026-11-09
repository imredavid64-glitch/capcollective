import Link from 'next/link';

const DOCS_BASE = 'https://imredavid64-glitch.github.io/capcollective';

export function DataSourceBanner({ dataSource }: { dataSource: 'live' | 'demo' }) {
  if (dataSource === 'live') {
    return (
      <div className="mb-6 rounded-lg border border-cap-200 bg-cap-50 p-4 text-sm text-cap-800">
        <span className="inline-flex items-center gap-2 font-medium">
          <span className="h-2 w-2 rounded-full bg-cap-600" />
          Live data from your configured Google Sheet
        </span>
      </div>
    );
  }

  return (
    <div className="mb-6 rounded-lg border border-earth-200 bg-earth-50 p-4 text-sm text-earth-800">
      <p className="font-medium">Bundled sample data</p>
      <p className="mt-1">
        This page is showing demo values because no Google Sheet is connected. Configure it in{' '}
        <Link href="/settings" className="underline font-medium">Settings</Link>{' '}
        or read the{' '}
        <a href={`${DOCS_BASE}/technical/dashboard/`} className="underline font-medium" target="_blank" rel="noopener noreferrer">
          deployment guide
        </a>.
      </p>
    </div>
  );
}
