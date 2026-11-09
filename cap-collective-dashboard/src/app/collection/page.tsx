import { DataSourceBanner, CollectionChart, SensorStatus } from '@/components/dashboard';
import { Card, CardHeader, CardTitle, CardContent } from '@/components/ui/Card';
import { fetchDashboardData } from '@/lib/data';
import { formatNumber } from '@/lib/utils';
import { ExternalLink } from 'lucide-react';

export const dynamic = 'force-dynamic';

const DOCS_BASE = 'https://imredavid64-glitch.github.io/capcollective';

export const metadata = {
  title: 'Collection Log',
  description: 'Weekly cap collection and sensor readings for the Cap Collective program.',
};

export default async function CollectionPage() {
  const data = await fetchDashboardData();
  const totalCaps = data.collectionTrend.reduce((sum, point) => sum + point.count, 0);

  return (
    <div className="mx-auto max-w-7xl px-4 sm:px-6 lg:px-8 py-8 sm:py-12">
      <div className="mb-8">
        <h1 className="text-3xl sm:text-4xl font-display font-bold text-gray-900 tracking-tight">Collection Log</h1>
        <p className="mt-2 text-lg text-gray-600 max-w-2xl">
          Weekly counts, weights, and sensor readings. Log data in the Command Center, or let ESP32 nodes send it automatically.
        </p>
      </div>

      <DataSourceBanner dataSource={data.dataSource} />

      <Card variant="outlined" padding="md" className="mb-8">
        <CardHeader>
          <CardTitle className="text-lg">Trend Summary</CardTitle>
        </CardHeader>
        <CardContent className="text-sm text-gray-700">
          {formatNumber(totalCaps)} caps across {data.collectionTrend.length} tracked weeks and{' '}
          {data.sensorData.length} sensor readings.
        </CardContent>
      </Card>

      <div className="grid gap-6 lg:grid-cols-2 mb-8">
        <CollectionChart
          data={data.collectionTrend}
          metric="count"
          title="Weekly Cap Collection"
          description="Caps collected per week"
        />
        <CollectionChart
          data={data.collectionTrend}
          metric="weight"
          title="Weekly Weight"
          description="Kilograms per week"
        />
      </div>

      <SensorStatus
        data={data.sensorData}
        title="Collection Bin Status"
        description="Latest IR sensor readings from collection boxes"
      />

      <div className="mt-8 flex flex-wrap gap-4 text-sm">
        <a
          href={`${DOCS_BASE}/implementation/command-center/`}
          className="inline-flex items-center gap-1.5 text-cap-700 hover:text-cap-800 underline"
          target="_blank"
          rel="noopener noreferrer"
        >
          <ExternalLink className="h-4 w-4" /> Command Center Sheets
        </a>
        <a
          href={`${DOCS_BASE}/technical/iot/`}
          className="inline-flex items-center gap-1.5 text-cap-700 hover:text-cap-800 underline"
          target="_blank"
          rel="noopener noreferrer"
        >
          <ExternalLink className="h-4 w-4" /> IoT & live tracking
        </a>
      </div>
    </div>
  );
}
