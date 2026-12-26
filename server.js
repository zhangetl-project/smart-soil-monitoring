const path = require("path");
require("dotenv").config({ path: path.join(__dirname, ".env"), quiet: true });
const express = require("express");
const { createClient } = require("@supabase/supabase-js");

const { SUPABASE_URL, SUPABASE_SECRET_KEY, PORT = 3000 } = process.env;
if (!SUPABASE_URL || !SUPABASE_SECRET_KEY) {
  console.error("Isi SUPABASE_URL dan SUPABASE_SECRET_KEY di file .env");
  process.exit(1);
}
const supabase = createClient(SUPABASE_URL, SUPABASE_SECRET_KEY);
const app = express();
app.use(express.json());
app.use(express.static(path.join(__dirname, "public")));

const fail = (res, error) => {
  console.error("Supabase error:", error.message);
  res.status(500).json({ success: false, message: "Database gagal", detail: error.message });
};
const inRange = (n, max) => Number.isFinite(n) && n >= 0 && n <= max;

app.post("/api/sensor-data", async (req, res) => {
  const { device_id, sensor_value, moisture } = req.body || {};
  if (typeof device_id !== "string" || !device_id.trim() || !inRange(sensor_value, 4095) || !inRange(moisture, 100)) {
    return res.status(400).json({ success: false, message: "Data sensor tidak valid" });
  }
  const status = moisture < 30 ? "Kering" : moisture < 70 ? "Normal" : "Basah";
  const { data, error } = await supabase
    .from("sensor_readings")
    .insert({ device_id, sensor_value, moisture, status })
    .select()
    .single();
  if (error) return fail(res, error);
  res.status(201).json({ success: true, data });
});

app.get("/api/sensor-data", async (req, res) => {
  const { data, error } = await supabase
    .from("sensor_readings")
    .select("*")
    .order("created_at", { ascending: false })
    .limit(20);
  if (error) return fail(res, error);
  res.json({ success: true, data });
});

app.listen(PORT, () => console.log(`Buka http://localhost:${PORT}`));
