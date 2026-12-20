import { Vector3 } from 'three'
type Frame = { p: Vector3; yaw: number; pitch: number }
export class PlayerHistory {
  private frames: Frame[] = []
  private cursor = 0
  private remaining = 0
  get count() {
    return this.frames.length
  }
  get active() {
    return this.remaining > 0
  }
  record(p: Vector3, yaw: number, pitch: number) {
    if (this.active) return
    const f = (this.frames[this.cursor] ??= { p: new Vector3(), yaw, pitch })
    f.p.copy(p)
    f.yaw = yaw
    f.pitch = pitch
    this.cursor = (this.cursor + 1) % 300
  }
  begin() {
    if (this.active || this.count < 300) return false
    this.remaining = 300
    return true
  }
  next() {
    if (!this.active) return
    this.remaining = Math.max(0, this.remaining - 4)
    const f = this.frames[(this.cursor + this.remaining) % 300]
    if (!this.active) {
      this.frames = []
      this.cursor = 0
    }
    return f
  }
}
