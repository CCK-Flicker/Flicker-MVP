import { puzzles, names, records } from '../levels/levels'
import { discover, type Save, type Ending } from '../core/SaveManager'
export class Timeline {
  currentTime: number
  minTime = 0
  locked = false
  rewindable = true
  forwardable = true
  interactionRange = 9
  constructor(
    public id: string,
    public initialTime: number,
    public maxTime: number,
    public objectType = id,
  ) {
    this.currentTime = initialTime
  }
  reset() {
    this.currentTime = this.initialTime
  }
  get name() {
    return names[this.id] ?? (this.objectType === 'piston' ? '피스톤 ' : '수용기 ') + this.id
  }
}
type Zone = { z: number; y: number }
export class Shift {
  targets: Record<string, Timeline> = {}
  battery = 0
  capacity = 10
  personal = 5
  dead = false
  stamped = false
  equipped = true
  pressed = false
  pin = false
  crossed = false
  authenticated = false
  hours = 0
  settled = false
  mode = false
  private busy = false
  constructor(
    public stage: number,
    public save: Save,
  ) {
    this.capacity = stage === 4 ? 3 : 10
    this.equipped = stage > 0
    for (let [id, t, max] of puzzles[stage]) {
      const obj = new Timeline(
        id,
        t,
        max,
        stage === 6 ? 'piston' : stage === 4 && id !== 'bridge' ? 'receiver' : id,
      )
      obj.locked = stage === 10
      this.targets[id] = obj
    }
  }
  t(id: string) {
    return this.targets[id]?.currentTime ?? 0
  }
  get total() {
    return (
      this.battery + this.personal + Object.values(this.targets).reduce((n, o) => n + o.currentTime, 0)
    )
  }
  get checkpoint() {
    return !this.dead && this.battery === 0
  }
  get access() {
    return this.save.admin && this.save.docs.includes('maintenance')
  }
  get midway() {
    return this.checkpoint && (this.crossed || (this.t('A') === 3 && this.t('B') === 6))
  }
  get solved() {
    if (!this.checkpoint) return false
    const t = (k: string) => this.t(k)
    switch (this.stage) {
      case 0:
        return this.equipped && this.stamped
      case 1:
        return !t('bridge') && t('plant') === 5
      case 2:
        return !t('crate') && t('clock') === 6
      case 3:
        return !t('glass') && t('ice') === 5 && t('belt') === 3
      case 4:
        return !t('bridge') && t('A') === 3 && t('B') === 2 && t('C') === 3
      case 5:
        return !t('bridge') && t('plant') === 3 && t('ice') === 2 && t('bomb') === 2
      case 6:
        return this.crossed && t('A') === 3 && t('B') === 5 && t('C') === 4
      case 7:
        return t('tank') === 12 && this.pin
      case 8:
        return this.pressed && t('receiver') === 5 && !this.personal
      case 9:
        return (
          this.pressed &&
          t('lift') === 10 &&
          t('safe') === 4 &&
          !t('bridge') &&
          !t('crate') &&
          !this.personal
        )
      case 10:
        return this.ending !== undefined
      default:
        return false
    }
  }
  get ending(): Ending | undefined {
    if (this.stage !== 10 || !this.checkpoint) return
    if (this.settled) return 'A'
    if (this.hours === 9 && this.authenticated) return 'B'
    if (this.access && this.mode && !this.t('gate') && this.t('plant') === 9) return 'C'
  }
  action(id: string) {
    if (this.dead || this.busy) return false
    if (this.stage === 0) {
      if (id === 'stamp') this.stamped = true
      else if (id === 'tool' && this.stamped) this.equipped = true
      else return false
    } else if ((this.stage === 8 || this.stage === 9) && id === 'button') {
      if (this.stage === 9 && this.t('lift') !== 5) return false
      this.pressed = true
    } else if (this.stage === 10 && !this.ending) {
      if (id === 'settle' && !this.mode && !this.hours) this.settled = true
      else if (id === 'auth' && this.save.admin) this.authenticated = true
      else if (id === 'life' && this.authenticated && !this.mode && !this.hours) this.hours = -9
      else if (id === 'route' && this.hours === -9) this.hours = 9
      else if (id === 'manage' && this.authenticated && this.access && !this.hours) {
        this.mode = true
        this.targets.gate.locked = this.targets.plant.locked = false
      } else return false
    } else return false
    return true
  }
  password(code: string) {
    return (this.pin = this.stage === 7 && this.t('tank') === 12 && code === '1847')
  }
  rewind() {
    if (
      this.stage < 8 ||
      this.stage > 9 ||
      this.personal !== 5 ||
      this.battery + 5 > this.capacity ||
      this.dead ||
      this.busy
    )
      return false
    this.personal = 0
    this.battery += 5
    return true
  }
  // Negative changes recover time. Quote both sides before committing either.
  quote(id: string, direction: -1 | 1, unit: number, zone: Zone) {
    const o = this.targets[id],
      s = this.stage,
      t = (k: string) => this.t(k)
    if (
      !o ||
      this.busy ||
      o.locked ||
      this.dead ||
      !Number.isSafeInteger(unit) ||
      unit <= 0 ||
      Math.abs(direction) !== 1
    )
      return 0
    if ((direction < 0 && !o.rewindable) || (direction > 0 && !o.forwardable)) return 0
    let lo = o.minTime,
      hi = o.maxTime
    if (s === 4) {
      if (id === 'bridge') {
        lo = t('A') < 3 || zone.z > -4 ? 5 : t('B') < 2 || zone.z > -10 ? 3 : 0
        hi = zone.z < -10 ? 3 : zone.z < -4 ? 5 : 8
      }
      if ((id === 'B' && zone.z > -4) || (id === 'C' && zone.z > -10)) return 0
    }
    if (s === 6 && ((id === 'A' && this.crossed) || (id === 'C' && !this.crossed))) return 0
    if (s === 9 && id === 'lift') {
      if (t('safe') !== 4 || zone.y < 3.8) return 0
      if (!this.pressed) hi = 5
    }
    if ((id === 'belt' && t('ice') < 5) || (id === 'crate' && s === 9 && t('safe') < 4)) return 0
    if (id === 'receiver' && s === 8 && zone.y < 3.8) return 0
    const n =
      direction < 0
        ? Math.min(t(id) - lo, this.capacity - this.battery)
        : Math.min(hi - t(id), this.battery)
    return n <= 0 ? 0 : direction * Math.min(n, unit)
  }
  transfer(id: string, delta: number, zone: Zone) {
    if (!delta || this.quote(id, delta < 0 ? -1 : 1, Math.abs(delta), zone) !== delta) return false
    this.targets[id].currentTime += delta
    this.battery -= delta
    this.busy = true
    if (id === 'bomb' && this.t(id) >= 3) this.dead = true
    if (this.stage === 7 && !this.t(id) && records[id]) {
      discover(this.save.docs, id)
      if (id === 'bill') discover(this.save.docs, 'maintenance')
    }
    return true
  }
  finish() {
    this.busy = false
  }
  reset() {
    return new Shift(this.stage, this.save)
  }
}
