export function pace(metres: number, seconds: number): string {
  return `${Math.round(metres / seconds * 3.6)} km/h`;
}
