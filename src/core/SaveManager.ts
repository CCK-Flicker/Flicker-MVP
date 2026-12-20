export type Ending = 'A' | 'B' | 'C'
export type Quality = '낮음' | '보통' | '높음'
export const fresh = () => ({
  stage: 0,
  completed: [] as number[],
  docs: [] as string[],
  admin: false,
  deaths: 0,
  endings: [] as Ending[],
  seconds: 0,
  shifts: 0,
  quality: '높음' as Quality,
  volume: 0.48,
  mute: false,
  sensitivity: 1,
})
export type Save = ReturnType<typeof fresh>
const key = 'dot.shift.v1'
export function read() {
  try {
    return { ...fresh(), ...JSON.parse(localStorage.getItem(key) ?? '{}') } as Save
  } catch {
    return fresh()
  }
}
export function persist(save: Save) {
  try {
    localStorage.setItem(key, JSON.stringify(save))
    return true
  } catch {
    return false
  }
}
export function discover<T>(list: T[], value: T) {
  if (!list.includes(value)) list.push(value)
}
