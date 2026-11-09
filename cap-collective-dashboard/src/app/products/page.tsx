import { DataSourceBanner, ProductMixChart } from '@/components/dashboard';
import { Card, CardHeader, CardTitle, CardContent } from '@/components/ui/Card';
import { fetchDashboardData } from '@/lib/data';
import { formatCurrency, formatNumber } from '@/lib/utils';
import { ExternalLink } from 'lucide-react';

export const dynamic = 'force-dynamic';

const DOCS_BASE = 'https://imredavid64-glitch.github.io/capcollective';

export const metadata = {
  title: 'Product Catalog',
  description: 'Products manufactured and sold through the Cap Collective program.',
};

export default async function ProductsPage() {
  const data = await fetchDashboardData();
  const totalRevenue = data.productMix.reduce((sum, p) => sum + p.revenue, 0);

  return (
    <div className="mx-auto max-w-7xl px-4 sm:px-6 lg:px-8 py-8 sm:py-12">
      <div className="mb-8">
        <h1 className="text-3xl sm:text-4xl font-display font-bold text-gray-900 tracking-tight">Product Catalog</h1>
        <p className="mt-2 text-lg text-gray-600 max-w-2xl">
          Coasters, keychains, organizers, tiles, and seedling pots made from collected HDPE/PP caps.
        </p>
      </div>

      <DataSourceBanner dataSource={data.dataSource} />

      <div className="grid gap-6 lg:grid-cols-2 mb-8">
        <ProductMixChart
          data={data.productMix}
          metric="revenue"
          title="Revenue Mix"
          description="Revenue by product line"
        />
        <ProductMixChart
          data={data.productMix}
          metric="quantityMade"
          title="Units Produced"
          description="Units manufactured by product line"
        />
      </div>

      <Card variant="outlined" padding="md" className="mb-8">
        <CardHeader>
          <CardTitle className="text-lg">Product Lines</CardTitle>
        </CardHeader>
        <CardContent className="overflow-x-auto">
          <table className="w-full text-sm">
            <thead>
              <tr className="text-left text-gray-500 border-b border-gray-200">
                <th className="py-2 pr-4 font-medium">SKU</th>
                <th className="py-2 pr-4 font-medium">Product</th>
                <th className="py-2 pr-4 font-medium text-right">Made</th>
                <th className="py-2 pr-4 font-medium text-right">Sold</th>
                <th className="py-2 pr-4 font-medium text-right">Price</th>
                <th className="py-2 pr-4 font-medium text-right">Revenue</th>
                <th className="py-2 font-medium text-right">Margin</th>
              </tr>
            </thead>
            <tbody>
              {data.productMix.map((product) => (
                <tr key={product.sku} className="border-b border-gray-100 last:border-0">
                  <td className="py-2 pr-4 font-mono text-xs text-gray-600">{product.sku}</td>
                  <td className="py-2 pr-4 text-gray-900">{product.name}</td>
                  <td className="py-2 pr-4 text-right">{formatNumber(product.quantityMade)}</td>
                  <td className="py-2 pr-4 text-right">{formatNumber(product.quantitySold)}</td>
                  <td className="py-2 pr-4 text-right">{formatCurrency(product.price)}</td>
                  <td className="py-2 pr-4 text-right">{formatCurrency(product.revenue)}</td>
                  <td className="py-2 text-right">{product.margin}%</td>
                </tr>
              ))}
            </tbody>
            <tfoot>
              <tr className="font-semibold text-gray-900">
                <td className="py-3 pr-4" colSpan={5}>Total</td>
                <td className="py-3 pr-4 text-right">{formatCurrency(totalRevenue)}</td>
                <td />
              </tr>
            </tfoot>
          </table>
        </CardContent>
      </Card>

      <a
        href={`${DOCS_BASE}/business/product-development/`}
        className="inline-flex items-center gap-1.5 text-cap-700 hover:text-cap-800 underline text-sm"
        target="_blank"
        rel="noopener noreferrer"
      >
        <ExternalLink className="h-4 w-4" /> Product development, QC, and pricing guide
      </a>
    </div>
  );
}
