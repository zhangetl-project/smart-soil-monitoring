create table if not exists public.sensor_readings (
  id bigint generated always as identity primary key,
  device_id text not null,
  sensor_value numeric not null,
  moisture numeric not null,
  status text not null,
  created_at timestamptz not null default now()
);
alter table public.sensor_readings enable row level security;
grant select, insert on public.sensor_readings to service_role;
