import RAPIER from '@dimforge/rapier3d-compat'
import { Vector3 } from 'three'
export const STEP = 1 / 60
export type Block = { x: number; y: number; z: number; w: number; h: number; d: number }
export type Body = { collider: RAPIER.Collider; box: Block; delta: Vector3; enabled: boolean }
export const block = (x: number, y: number, z: number, w: number, h: number, d: number): Block => ({
  x,
  y,
  z,
  w,
  h,
  d,
})
export function inside(b: Block, p: Vector3, margin = 0) {
  return Math.abs(b.x - p.x) < b.w / 2 + margin && Math.abs(b.z - p.z) < b.d / 2 + margin
}
export class PhysicsWorld {
  world = new RAPIER.World({ x: 0, y: -18, z: 0 })
  control = this.world.createCharacterController(0.012)
  capsule = this.world.createCollider(RAPIER.ColliderDesc.capsule(0.58, 0.32))
  bodies: Body[] = []
  feet = new Vector3()
  velocity = new Vector3()
  ground = false
  private coyote = 0
  private buffer = 0
  ride?: Body
  constructor(spawn: Vector3) {
    this.feet.copy(spawn)
    this.world.timestep = STEP
    this.control.enableAutostep(0.29, 0.22, false)
    this.control.enableSnapToGround(0.16)
    this.control.setMaxSlopeClimbAngle(0.85)
    this.control.setMinSlopeSlideAngle(0.9)
    this.sync()
  }
  private sync() {
    let p = this.feet
    this.capsule.setTranslation({ x: p.x, y: p.y + 0.9, z: p.z })
  }
  add(b: Block) {
    const collider = this.world.createCollider(
      RAPIER.ColliderDesc.cuboid(b.w / 2, b.h / 2, b.d / 2).setTranslation(b.x, b.y, b.z),
    )
    const body = { collider, box: b, delta: new Vector3(), enabled: true }
    this.bodies.push(body)
    return body
  }
  move(body: Body, b: Block, enabled = true) {
    const { collider, box } = body
    body.delta.set(b.x - box.x, b.y - box.y, b.z - box.z)
    if (enabled !== body.enabled) collider.setEnabled(enabled)
    if (body.delta.lengthSq()) collider.setTranslation(b)
    if (b.w !== box.w || b.h !== box.h || b.d !== box.d)
      collider.setHalfExtents({ x: b.w / 2, y: b.h / 2, z: b.d / 2 })
    body.enabled = enabled
    body.box = b
  }
  stand(b: Block) {
    return inside(b, this.feet, 0.1) && Math.abs(this.feet.y - b.y - b.h / 2) < 0.08
  }
  jump() {
    this.buffer = 0.15
  }
  step(wish: Vector3, rewind?: Vector3) {
    const p = this.feet,
      v = this.velocity
    if (rewind) {
      p.copy(rewind)
      v.setScalar(0)
      this.ride = undefined
      this.ground = false
      this.sync()
      this.world.step()
      return
    }
    if (this.ride?.enabled) p.add(this.ride.delta)
    this.sync()
    this.world.step()
    this.buffer -= STEP
    this.coyote = this.ground ? 0.105 : this.coyote - STEP
    if (this.buffer > 0 && this.coyote > 0) {
      v.y = 6.75
      this.coyote = this.buffer = 0
    } else v.y = Math.max(-28, v.y - 18 * STEP)
    const a = this.ground ? 0.36 : 0.085
    v.x += (wish.x - v.x) * a
    v.z += (wish.z - v.z) * a
    const ctrl = this.control
    ctrl.computeColliderMovement(
      this.capsule,
      v.clone().multiplyScalar(STEP),
      undefined,
      undefined,
      (c) => c.handle !== this.capsule.handle,
    )
    p.add(ctrl.computedMovement())
    this.ground = ctrl.computedGrounded()
    if (this.ground && v.y < 0) v.y = 0
    if (v.y > 0 && ctrl.computedMovement().y < 0.0001) v.y = 0
    this.ride = this.ground ? this.bodies.find((b) => b.enabled && this.stand(b.box)) : undefined
    this.sync()
  }
  dispose() {
    this.world.free()
  }
}
