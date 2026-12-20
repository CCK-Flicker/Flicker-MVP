import * as T from 'three'
import type { Level } from '../levels/LevelManager'
import type { Target } from '../levels/Room'
const ray = new T.Raycaster(),
  center = new T.Vector2(),
  box = new T.Box3(),
  point = new T.Vector3()
export type Hit = { target: Target; point: T.Vector3; distance: number }
export function pick({ room, actors }: Level, camera: T.PerspectiveCamera) {
  camera.updateMatrixWorld()
  ray.setFromCamera(center, camera)
  let hit: Hit | undefined
  for (let target of room.targets) {
    if (!target.root.visible) continue
    target.root.updateWorldMatrix(true, true)
    const h = ray
      .intersectObject(target.root, true)
      .find((q) => q.object.visible && q.object.parent?.visible && q.object.parent?.parent?.visible)
    if (h && h.distance <= target.range && (!hit || h.distance < hit.distance))
      hit = { target, point: h.point, distance: h.distance }
  }
  if (!hit) return
  for (let body of room.physics.bodies) {
    if (!body.enabled || actors[hit.target.id]?.colliders.some((c) => c.body === body)) continue
    const b = body.box
    box.min.set(b.x - b.w / 2, b.y - b.h / 2, b.z - b.d / 2)
    box.max.set(b.x + b.w / 2, b.y + b.h / 2, b.z + b.d / 2)
    if (ray.ray.intersectBox(box, point) && point.distanceTo(camera.position) < hit.distance - 0.32)
      return
  }
  return hit
}
