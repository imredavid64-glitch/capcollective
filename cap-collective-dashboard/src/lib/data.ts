import { DashboardData, ImpactMetrics, CollectionDataPoint, ProductData, StudentLeaderboardEntry, SensorDataPoint } from '@/types';

// Configuration - Replace with your actual Google Sheets IDs
export const SHEETS_CONFIG = {
  // Get these from your Google Sheet URL: https://docs.google.com/spreadsheets/d/{SHEET_ID}/edit#gid={GID}
  sheetId: process.env.NEXT_PUBLIC_SHEETS_ID || 'YOUR_SHEET_ID_HERE',
  tabs: {
    impactDashboard: process.env.NEXT_PUBLIC_GID_IMPACT || '0',
    collectionTracker: process.env.NEXT_PUBLIC_GID_COLLECTION || '0',
    productInventory: process.env.NEXT_PUBLIC_GID_PRODUCTS || '0',
    studentRoles: process.env.NEXT_PUBLIC_GID_ROLES || '0',
    sensorDataLog: process.env.NEXT_PUBLIC_GID_SENSORS || '0',
  },
};

// Build CSV export URLs
export function buildCsvUrl(gid: string): string {
  const base = `https://docs.google.com/spreadsheets/d/${SHEETS_CONFIG.sheetId}/export`;
  return `${base}?format=csv&gid=${gid}`;
}

// RFC 4180 style CSV parser: handles quoted cells containing commas, doubled
// quotes ("") and line breaks, plus CRLF. Google Sheets quotes formatted values
// such as "1,234" or "$2,847.50", so a plain split(',') would corrupt them.
function parseCsvRows(text: string): string[][] {
  const rows: string[][] = [];
  let row: string[] = [];
  let cell = '';
  let inQuotes = false;
  let wasQuoted = false;

  const endCell = () => {
    row.push(cell.trim());
    cell = '';
    wasQuoted = false;
  };
  const endRow = () => {
    endCell();
    if (row.some(c => c !== '')) rows.push(row);
    row = [];
  };

  for (let i = 0; i < text.length; i++) {
    const ch = text[i];
    if (inQuotes) {
      if (ch === '"') {
        if (text[i + 1] === '"') {
          cell += '"';
          i++;
        } else {
          inQuotes = false;
        }
      } else {
        cell += ch;
      }
    } else if (ch === '"' && !wasQuoted && cell.trim() === '') {
      cell = '';
      inQuotes = true;
      wasQuoted = true;
    } else if (ch === ',') {
      endCell();
    } else if (ch === '\n' || ch === '\r') {
      if (ch === '\r' && text[i + 1] === '\n') i++;
      endRow();
    } else {
      cell += ch;
    }
  }
  endRow();
  return rows;
}

// Parse CSV text to array of objects keyed by the header row.
// Rows whose cell count differs from the header are dropped.
export function parseCsv(csvText: string): Record<string, string>[] {
  const all = parseCsvRows(csvText);
  if (all.length < 2) return [];

  const headers = all[0];
  const rows: Record<string, string>[] = [];
  for (let i = 1; i < all.length; i++) {
    const values = all[i];
    if (values.length === headers.length) {
      const row: Record<string, string> = {};
      headers.forEach((header, index) => {
        row[header] = values[index];
      });
      rows.push(row);
    }
  }
  return rows;
}

// Header matching ignores case, spaces and punctuation, so "Role(s)", "Roles"
// and "role" are the same column, and "Cap Count" can stand in for "Count".
function norm(s: string): string {
  return s.toLowerCase().replace(/[^a-z0-9]/g, '');
}

function pick(row: Record<string, string>, ...names: string[]): string | undefined {
  const wanted = names.map(norm);
  for (const key of Object.keys(row)) {
    if (wanted.includes(norm(key)) && row[key] !== '') return row[key];
  }
  return undefined;
}

// Parses "1,234", "$2,847.50", "70%" and "12" safely. Anything unreadable becomes 0.
// Note: European decimal commas ("2,5") are read as thousands separators.
function num(value: string | undefined): number {
  if (!value) return 0;
  const n = parseFloat(value.replace(/[^0-9.\-]/g, ''));
  return Number.isFinite(n) ? n : 0;
}

// Fetch and parse a CSV tab
async function fetchSheetTab(gid: string): Promise<Record<string, string>[]> {
  try {
    const url = buildCsvUrl(gid);
    const response = await fetch(url, { 
      cache: 'no-store',
      headers: {
        'Accept': 'text/csv',
      }
    });
    
    if (!response.ok) {
      console.warn(`Failed to fetch sheet tab ${gid}: ${response.status}`);
      return [];
    }
    
    const text = await response.text();
    // A sheet that is not published returns an HTML sign-in page, not CSV.
    if (/^\s*<(!doctype|html)/i.test(text)) {
      console.warn(`Sheet tab ${gid} returned HTML; publish the sheet to the web as CSV.`);
      return [];
    }
    return parseCsv(text);
  } catch (error) {
    console.error(`Error fetching sheet tab ${gid}:`, error);
    return [];
  }
}

// Metric names accepted for each impact figure, in either sheet layout.
const IMPACT_FIELDS = {
  capsCollected: ['Caps Collected', 'caps_collected'],
  weightKg: ['Weight (kg)', 'Weight Diverted (kg)', 'weight_kg'],
  co2eAvoided: ['CO2e Avoided (kg)', 'co2e_avoided'],
  productsMade: ['Products Made', 'products_made'],
  revenue: ['Revenue ($)', 'Revenue (USD)', 'Revenue', 'revenue'],
  studentsEngaged: ['Students Engaged', 'students_engaged'],
  lastUpdated: ['Last Updated', 'last_updated'],
};

// Reads either layout: one wide row (a column per metric) or the Command Center
// template's vertical Metric / Value rows. Returns null if no metric is recognised.
function parseImpactRows(data: Record<string, string>[]): ImpactMetrics | null {
  const first = data[0];
  const vertical = Object.keys(first).some(k => norm(k) === 'metric');
  const lookup = (names: string[]): string | undefined => {
    if (!vertical) return pick(first, ...names);
    const wanted = names.map(norm);
    const hit = data.find(r => wanted.includes(norm(pick(r, 'Metric') || '')));
    return hit ? pick(hit, 'Value') : undefined;
  };

  const raw = {
    capsCollected: lookup(IMPACT_FIELDS.capsCollected),
    weightKg: lookup(IMPACT_FIELDS.weightKg),
    co2eAvoided: lookup(IMPACT_FIELDS.co2eAvoided),
    productsMade: lookup(IMPACT_FIELDS.productsMade),
    revenue: lookup(IMPACT_FIELDS.revenue),
    studentsEngaged: lookup(IMPACT_FIELDS.studentsEngaged),
  };
  if (Object.values(raw).every(v => v === undefined)) return null;

  return {
    capsCollected: Math.round(num(raw.capsCollected)),
    weightKg: num(raw.weightKg),
    co2eAvoided: num(raw.co2eAvoided),
    productsMade: Math.round(num(raw.productsMade)),
    revenue: num(raw.revenue),
    studentsEngaged: Math.round(num(raw.studentsEngaged)),
    lastUpdated: lookup(IMPACT_FIELDS.lastUpdated) || new Date().toISOString(),
  };
}

// "live" only when the impact tab was reachable AND its columns were recognised.
async function loadImpact(): Promise<{ metrics: ImpactMetrics; live: boolean }> {
  const data = await fetchSheetTab(SHEETS_CONFIG.tabs.impactDashboard);
  const parsed = data.length > 0 ? parseImpactRows(data) : null;
  if (!parsed) {
    return { metrics: getMockImpactMetrics(), live: false };
  }
  return { metrics: parsed, live: true };
}

export async function fetchImpactMetrics(): Promise<ImpactMetrics> {
  return (await loadImpact()).metrics;
}

export async function fetchCollectionTrend(): Promise<CollectionDataPoint[]> {
  const data = await fetchSheetTab(SHEETS_CONFIG.tabs.collectionTracker);
  
  if (data.length === 0) {
    return getMockCollectionTrend();
  }
  
  return data
    .filter(row => pick(row, 'Date') && pick(row, 'Count', 'Cap Count', 'Caps'))
    .map(row => ({
      date: pick(row, 'Date') as string,
      count: Math.round(num(pick(row, 'Count', 'Cap Count', 'Caps'))),
      weightKg: num(pick(row, 'Weight (kg)', 'Weight_kg')),
      location: pick(row, 'Location') || 'Unknown',
    }))
    .slice(-52); // Last 52 weeks
}

export async function fetchProductMix(): Promise<ProductData[]> {
  const data = await fetchSheetTab(SHEETS_CONFIG.tabs.productInventory);
  
  if (data.length === 0) {
    return getMockProductMix();
  }
  
  return data
    .filter(row => pick(row, 'SKU') && pick(row, 'Product'))
    .map(row => {
      const quantitySold = Math.round(num(pick(row, 'Qty Sold', 'Quantity Sold')));
      const price = num(pick(row, 'Price'));
      const materialCost = num(pick(row, 'Material Cost', 'Material_Cost'));
      // The template's Revenue and Margin % are formulas; derive them if blank.
      const revenueCell = pick(row, 'Revenue');
      const marginCell = pick(row, 'Margin', 'Margin %');
      return {
        sku: pick(row, 'SKU') as string,
        name: pick(row, 'Product') as string,
        quantityMade: Math.round(num(pick(row, 'Qty Made', 'Quantity Made'))),
        quantitySold,
        price,
        revenue: revenueCell !== undefined ? num(revenueCell) : quantitySold * price,
        materialCost,
        margin:
          marginCell !== undefined
            ? num(marginCell)
            : price > 0
              ? Math.round(((price - materialCost) / price) * 100)
              : 0,
      };
    });
}

export async function fetchLeaderboard(): Promise<StudentLeaderboardEntry[]> {
  const data = await fetchSheetTab(SHEETS_CONFIG.tabs.studentRoles);
  
  if (data.length === 0) {
    return getMockLeaderboard();
  }
  
  return data
    .filter(row => pick(row, 'Student Code', 'Student Name', 'Name'))
    .map(row => ({
      name: pick(row, 'Student Code', 'Student Name', 'Name') || 'Anonymous',
      grade: pick(row, 'Grade') || 'N/A',
      role: pick(row, 'Role', 'Roles') || 'Member',
      hours: num(pick(row, 'Hours Logged', 'Hours')),
      capsCollected: Math.round(num(pick(row, 'Caps Collected', 'Caps_Collected'))),
    }))
    // The template has no per-student cap count, so fall back to hours logged.
    .sort((a, b) => b.capsCollected - a.capsCollected || b.hours - a.hours)
    .slice(0, 10)
    .map((entry, index) => ({
      ...entry,
      name: leaderboardLabel(entry.name, index),
    }));
}

// Student names are NOT shown on the public leaderboard unless the school opts in
// with SHOW_STUDENT_NAMES=true (server-side env var), after confirming it has
// family consent and approval from its data-protection officer.
function leaderboardLabel(name: string, index: number): string {
  return process.env.SHOW_STUDENT_NAMES === 'true' ? name : `Student ${index + 1}`;
}

export async function fetchSensorData(): Promise<SensorDataPoint[]> {
  const data = await fetchSheetTab(SHEETS_CONFIG.tabs.sensorDataLog);
  
  if (data.length === 0) {
    return getMockSensorData();
  }
  
  return data
    .filter(row => pick(row, 'Timestamp') && pick(row, 'Bin ID'))
    .map(row => {
      const temp = pick(row, 'Temperature', 'Temperature (C)');
      return {
        timestamp: pick(row, 'Timestamp') as string,
        binId: pick(row, 'Bin ID') as string,
        count: Math.round(num(pick(row, 'Count'))),
        fillPercent: num(pick(row, 'Fill %', 'Fill_Percent')),
        temperature: temp !== undefined ? num(temp) : 22,
        status: pick(row, 'Status') || 'OK',
      };
    })
    .slice(-100);
}

// Fetch all dashboard data in parallel
export async function fetchDashboardData(): Promise<DashboardData> {
  const [{ metrics: impact, live }, collectionTrend, productMix, leaderboard, sensorData] = await Promise.all([
    loadImpact(),
    fetchCollectionTrend(),
    fetchProductMix(),
    fetchLeaderboard(),
    fetchSensorData(),
  ]);
  
  return {
    impact,
    collectionTrend,
    productMix,
    leaderboard,
    sensorData,
    dataSource: live ? 'live' : 'demo',
  };
}

// Mock data for development/testing
function getMockImpactMetrics(): ImpactMetrics {
  return {
    capsCollected: 12450,
    weightKg: 43.6,
    co2eAvoided: 65.4,
    productsMade: 312,
    revenue: 2847.50,
    studentsEngaged: 87,
    lastUpdated: new Date().toISOString(),
  };
}

function getMockCollectionTrend(): CollectionDataPoint[] {
  const now = new Date();
  const data: CollectionDataPoint[] = [];
  
  for (let i = 20; i >= 0; i--) {
    const date = new Date(now);
    date.setDate(date.getDate() - i * 7);
    const baseCount = 400 + Math.random() * 300;
    const seasonalBoost = Math.sin((now.getMonth() - i * 0.25) * Math.PI / 6) * 100;
    
    data.push({
      date: date.toISOString().split('T')[0],
      count: Math.round(baseCount + seasonalBoost + Math.random() * 100),
      weightKg: Math.round((baseCount + seasonalBoost) * 0.0035 * 10) / 10,
      location: 'School Campus',
    });
  }
  
  return data;
}

function getMockProductMix(): ProductData[] {
  return [
    { sku: 'COASTER-4PK', name: 'Coaster Set (4)', quantityMade: 85, quantitySold: 62, price: 12, revenue: 744, materialCost: 1.20, margin: 70 },
    { sku: 'ORGANIZER-1', name: 'Desk Organizer', quantityMade: 42, quantitySold: 28, price: 18, revenue: 504, materialCost: 2.80, margin: 65 },
    { sku: 'KEYCHAIN-1', name: 'Keychain', quantityMade: 120, quantitySold: 95, price: 4, revenue: 380, materialCost: 0.60, margin: 80 },
    { sku: 'TILE-12', name: 'Outdoor Tile 12"', quantityMade: 15, quantitySold: 8, price: 25, revenue: 200, materialCost: 4.50, margin: 60 },
    { sku: 'POT-SEED', name: 'Seedling Pot', quantityMade: 50, quantitySold: 35, price: 6, revenue: 210, materialCost: 0.90, margin: 75 },
  ];
}

function getMockLeaderboard(): StudentLeaderboardEntry[] {
  return [
    { name: 'Student 1', grade: '11', role: 'Data Analyst', hours: 42, capsCollected: 2340 },
    { name: 'Student 2', grade: '10', role: 'Collection Captain', hours: 38, capsCollected: 1980 },
    { name: 'Student 3', grade: '9', role: 'Press Operator', hours: 35, capsCollected: 1650 },
    { name: 'Student 4', grade: '11', role: 'Design Engineer', hours: 40, capsCollected: 1520 },
    { name: 'Student 5', grade: '8', role: 'Shredder Operator', hours: 28, capsCollected: 1200 },
    { name: 'Student 6', grade: '7', role: 'Wash Station Lead', hours: 25, capsCollected: 980 },
    { name: 'Student 7', grade: '10', role: 'Business Manager', hours: 30, capsCollected: 870 },
    { name: 'Student 8', grade: '9', role: 'Quality Control', hours: 22, capsCollected: 760 },
  ];
}

function getMockSensorData(): SensorDataPoint[] {
  const now = new Date();
  const data: SensorDataPoint[] = [];
  
  for (let i = 0; i < 50; i++) {
    const timestamp = new Date(now);
    timestamp.setHours(timestamp.getHours() - i * 2);
    
    data.push({
      timestamp: timestamp.toISOString(),
      binId: ['CAFE-01', 'GYM-02', 'LIB-01', 'ENT-01'][Math.floor(Math.random() * 4)],
      count: Math.floor(Math.random() * 50) + 10,
      fillPercent: Math.floor(Math.random() * 80) + 10,
      temperature: 20 + Math.random() * 5,
      status: Math.random() > 0.95 ? 'ALERT' : 'OK',
    });
  }
  
  return data;
}