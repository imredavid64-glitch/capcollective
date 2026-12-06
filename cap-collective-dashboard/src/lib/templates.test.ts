import { readFileSync } from 'node:fs';
import { resolve } from 'node:path';
import { afterEach, beforeEach, describe, expect, it, vi } from 'vitest';
import {
  fetchCollectionTrend,
  fetchDashboardData,
  fetchLeaderboard,
  fetchProductMix,
  fetchSensorData,
  parseCsv,
} from '@/lib/data';

const template = (name: string) =>
  readFileSync(resolve(__dirname, '../../../csv', name), 'utf-8');

describe('parseCsv quoting', () => {
  it('keeps commas inside quoted cells', () => {
    const rows = parseCsv('Item,Amount\n"Press, small","$1,234.50"');
    expect(rows).toEqual([{ Item: 'Press, small', Amount: '$1,234.50' }]);
  });

  it('handles doubled quotes, CRLF and line breaks inside quotes', () => {
    const rows = parseCsv('a,b\r\n"say ""hi""","line1\nline2"\r\n');
    expect(rows).toEqual([{ a: 'say "hi"', b: 'line1\nline2' }]);
  });
});

describe('kit CSV templates are readable by the dashboard', () => {
  const mockFetch = vi.fn();
  beforeEach(() => {
    vi.stubGlobal('fetch', mockFetch);
  });
  afterEach(() => {
    vi.unstubAllGlobals();
    mockFetch.mockReset();
  });
  const ok = (body: string) => ({ ok: true, status: 200, text: async () => body });

  it('reads Cap Count from the Collection Tracker template', async () => {
    mockFetch.mockResolvedValue(ok(template('01_Collection_Tracker.csv')));
    const rows = await fetchCollectionTrend();
    expect(rows[0]).toMatchObject({ date: '2026-10-09', count: 842, location: 'Cafeteria' });
  });

  it('reads Role(s) and falls back to hours for ranking', async () => {
    mockFetch.mockResolvedValue(ok(template('03_Student_Roles.csv')));
    const rows = await fetchLeaderboard();
    expect(rows.length).toBeGreaterThan(0);
    expect(rows.some(r => r.role !== 'Member')).toBe(true);
    for (let i = 1; i < rows.length; i++) expect(rows[i - 1].hours).toBeGreaterThanOrEqual(rows[i].hours);
  });

  it('derives revenue and margin when the formula cells are blank', async () => {
    mockFetch.mockResolvedValue(ok(template('04_Product_Inventory.csv')));
    const rows = await fetchProductMix();
    const coaster = rows.find(r => r.sku === 'CST-001');
    expect(coaster).toMatchObject({ quantitySold: 40, price: 10, revenue: 400, margin: 75 });
  });

  it('reads Temperature (C) from the Sensor Data Log template', async () => {
    mockFetch.mockResolvedValue(ok(template('06_Sensor_Data_Log.csv')));
    const rows = await fetchSensorData();
    expect(rows[0]).toMatchObject({ binId: 'CAFE-01', temperature: 22, fillPercent: 42 });
  });

  it('reads the vertical Metric/Value Impact layout and formatted numbers', async () => {
    mockFetch.mockResolvedValue(
      ok(
        'Metric,Value,Formula Reference\n' +
          'Caps Collected,"12,450",x\nWeight Diverted (kg),43.6,x\nProducts Made,312,x\n' +
          'Revenue (USD),"$2,847.50",x\nStudents Engaged,87,x\nCO2e Avoided (kg),65.4,x'
      )
    );
    const data = await fetchDashboardData();
    expect(data.dataSource).toBe('live');
    expect(data.impact).toMatchObject({
      capsCollected: 12450,
      weightKg: 43.6,
      productsMade: 312,
      revenue: 2847.5,
      studentsEngaged: 87,
      co2eAvoided: 65.4,
    });
  });

  it('reports demo data when the sheet is unpublished (HTML) or columns are unrecognised', async () => {
    mockFetch.mockResolvedValue(ok('<!DOCTYPE html><html><body>Sign in</body></html>'));
    expect((await fetchDashboardData()).dataSource).toBe('demo');
    mockFetch.mockResolvedValue(ok('Foo,Bar\n1,2'));
    expect((await fetchDashboardData()).dataSource).toBe('demo');
  });
});
