import * as T from 'three'
import { Kit, green, steel, dark, red, canvas, mascot } from '../rendering/Art'
import { PhysicsWorld, block, type Block } from '../physics/PhysicsWorld'
import { Shift } from '../time/TimeTransferSystem'
import { exits, starts, upper } from './levels'
export type Target = { id: string; label: string; root: T.Object3D; range: number }
export class Room {
  k = new Kit()
  scene = new T.Scene()
  fixed = this.k.group(this.scene)
  targets: Target[] = []
  anim: ((t: number, dt: number) => void)[] = []
  physics: PhysicsWorld
  stage: number
  end: number
  high: number
  spawn: T.Vector3
  wall?: T.Group
  director?: T.Group
  opened = 0
  clockHands?: T.Group[]
  monitor?: T.Mesh
  constructor(public shift: Shift) {
    const s = (this.stage = shift.stage)
    this.end = exits[s]
    this.high = upper[s]
    this.spawn = new T.Vector3(0, s === 8 ? 4.025 : 0.025, starts[s])
    this.physics = new PhysicsWorld(this.spawn)
  }
  solid(x: number, y: number, z: number, w: number, h: number, d: number, ink?: number) {
    if (ink !== undefined) this.k.box(this.fixed, x, y, z, w, h, d, ink)
    return this.physics.add(block(x, y, z, w, h, d))
  }
  target(id: string, label: string, root: T.Object3D, range = 3.3) {
    this.targets.push({ id, label, root, range })
  }
  panel(id: string, label: string, x: number, y: number, z: number, txt: string, color = green, ry = 0) {
    const k = this.k,
      g = k.group(this.scene, x, y, z, ry)
    k.box(g, 0, -0.58, 0, 0.44, 1.2, 0.36, dark, 0.035)
    k.box(g, 0, 0, 0, 0.8, 0.66, 0.38, color, 0.05)
    k.label(g, 0, 0.14, 0.2, 0.74, 0.16, txt, '#f1efdb', '#1b2823', 0, true)
    k.tube(g, 0, -0.1, 0.22, 0.126, 0.06, steel, 'z')
    k.tube(g, 0, -0.1, 0.27, 0.09, 0.07, k.basic(id === 'button' ? red : 0xb5fddb), 'z')
    k.ao(this.fixed, x, y - 1.16, z, 1.3, 1.1)
    const body = this.solid(x, y - 0.4, z, 0.52, 1.5, 0.46)
    if (id === 'manage') this.anim.push(() => this.physics.move(body, body.box, g.visible))
    this.target(id, label, g, 3.7)
    return g
  }
  dispose() {
    this.scene.traverse((a) => {
      if (a instanceof T.InstancedMesh) a.dispose()
      if (a instanceof T.DirectionalLight) a.shadow.dispose()
    })
    this.k.dispose()
    this.physics.dispose()
  }
}
export function clockFace(k: Kit, parent: T.Object3D, x: number, y: number, z: number, r: number) {
  const g = k.group(parent, x, y, z)
  k.tube(g, 0, 0, 0, r, r * 0.2, dark, 'z', 48)
  k.ring(g, 0, 0, r * 0.105, r * 0.95, r * 0.04, steel)
  k.plane(
    g,
    0,
    0,
    r * 0.11,
    2 * r,
    2 * r,
    k.art('clock', () => {
      const c = canvas()
      c.translate(256, 256)
      c.fillStyle = '#fcf5de'
      c.beginPath()
      c.arc(0, 0, 233, 0, Math.PI * 2)
      c.fill()
      c.fillStyle = '#192321'
      c.font = 'bold 43px Arial'
      c.textAlign = 'center'
      c.textBaseline = 'middle'
      for (let i = 1; i <= 60; i++) {
        c.rotate(Math.PI / 30)
        c.fillRect(-2, -224, i % 5 ? 3 : 8, i % 5 ? 10 : 23)
        if (!(i % 5)) {
          c.save()
          c.translate(0, -174)
          c.rotate((-i * Math.PI) / 30)
          c.fillText('' + i / 5, 0, 0)
          c.restore()
        }
      }
      c.font = 'bold 18px sans-serif'
      c.fillText('시 간 관 리 국', 0, 76)
      return c
    }),
  )
  const hands = [dark, dark, red].map((ink, i) => {
    const hand = k.group(g, 0, 0, r * (0.13 + 0.02 * i)),
      l = r * [0.47, 0.74, 0.85][i]
    k.box(hand, 0, l / 2, 0, r * [0.068, 0.045, 0.016][i], l, 0.006, ink)
    return hand
  })
  k.tube(g, 0, 0, r * 0.19, 0.05 * r, 0.02, red, 'z')
  return { g, hands }
}
export function poster(
  k: Kit,
  p: T.Object3D,
  x: number,
  y: number,
  z: number,
  h: number,
  ry = 0,
  boss = false,
) {
  const g = k.group(p, x, y, z, ry)
  k.box(g, 0, 0, 0, h * 0.72, h, 0.04, 0x563b28)
  k.plane(
    g,
    0,
    0,
    0.026,
    h * 0.68,
    h * 0.96,
    k.art('poster' + boss, () => {
      const c = canvas(448, 630)
      c.fillStyle = boss ? '#736657' : '#e7dbb8'
      c.fillRect(0, 0, 448, 630)
      c.fillStyle = '#183e32'
      c.fillRect(0, 490, 448, 140)
      if (boss) {
        c.fillStyle = '#242c26'
        c.beginPath()
        c.ellipse(225, 240, 108, 152, 0, 0, Math.PI * 2)
        c.fill()
        c.beginPath()
        c.ellipse(224, 489, 201, 141, 0, 0, Math.PI * 2)
        c.fill()
        c.fillStyle = '#e5d9c1'
        c.beginPath()
        c.moveTo(162, 365)
        c.lineTo(230, 476)
        c.lineTo(283, 370)
        c.fill()
        for (let i = 0; i < 34; i++) {
          c.fillStyle = i % 3 ? '#c6b796' : '#897e65'
          c.fillRect(95 + 55 * Math.sin(i), 150 + i * 5, 223 + 32 * Math.cos(i), 7)
        }
      } else {
        c.fillStyle = '#b24532'
        c.textAlign = 'center'
        c.font = '900 74px sans-serif'
        c.fillText('안 전 제 일', 224, 93)
        c.fillStyle = '#cb9241'
        c.beginPath()
        c.arc(224, 291, 160, 0, Math.PI * 2)
        c.fill()
        mascot(c, 224, 260, 140)
      }
      c.textAlign = 'center'
      c.fillStyle = '#f8efd3'
      c.font = '900 35px sans-serif'
      c.fillText(boss ? '초 대 국 장' : '시간은 자산입니다', 224, 551)
      c.font = 'bold 23px sans-serif'
      c.fillText(boss ? '제 000000 호' : '시 간 관 리 국', 224, 597)
      return c
    }),
  )
}
export function fixture(k: Kit, p: T.Object3D, x: number, y: number, z: number, w = 3) {
  k.box(p, x, y, z, w, 0.18, 0.72, steel)
  k.box(p, x, y - 0.09, z, w - 0.09, 0.08, 0.65, dark)
  for (let i = -1; i <= 1; i++)
    k.box(p, x, y - 0.146, z + i * 0.18, w - 0.23, 0.05, 0.112, k.basic(0xfffee3))
}
export function barrier(room: Room, b: Block, open: () => boolean, style: 'office' | 'door' | 'mid') {
  const { k, scene, physics } = room
  const g = k.group(scene, b.x, b.y, b.z)
  const office = style === 'office'
  k.box(g, 0, 0, 0, b.w, b.h, b.d, office ? 0xd8ccb0 : green)
  const front = b.d / 2
  if (office) {
    k.box(g, 0, 0.78 - b.h / 2, front, b.w, 1.56, 0.07, green)
    k.box(g, 0, 1.57 - b.h / 2, front, b.w, 0.09, 0.12, 0x563b28)
    for (let i = -4; i <= 4; i++) k.box(g, i * 1.15, 0, front, 0.011, b.h, 0.026, 0x827861)
    room.wall = g
  } else {
    for (let i = -b.h / 2 + 0.15; i < b.h / 2; i += 0.32) k.box(g, 0, i, front, b.w, 0.025, 0.04, dark)
    k.stripes(g, 0, -b.h / 2 + 0.12, front + 0.03, b.w, 0.2)
    k.label(
      g,
      0,
      0.28,
      front + 0.04,
      b.w * 0.64,
      0.52,
      style === 'mid' ? '잔량 검사' : '출 구  ↑',
      '#f6f3d7',
      '#21453c',
    )
    k.label(g, 0, -0.29, front + 0.04, b.w * 0.64, 0.22, '미반납 시간 반출 금지')
  }
  const body = physics.add(b)
  let u = 0
  room.anim.push((_t, dt) => {
    u = T.MathUtils.clamp(u + (open() ? dt : -dt) * (office ? 0.45 : 1), 0, 1)
    const dy = u * u * (3 - 2 * u) * (b.h + 0.2)
    g.position.y = b.y + dy
    physics.move(body, { ...b, y: g.position.y })
    if (style === 'door') room.opened = u
  })
  return g
}
