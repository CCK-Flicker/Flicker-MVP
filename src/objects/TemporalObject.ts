import * as T from 'three'
import { Room, clockFace } from '../levels/Room'
import { archiveFilm } from '../levels/Details'
import { Timeline } from '../time/TimeTransferSystem'
import { block, type Block, type Body } from '../physics/PhysicsWorld'
import { amber, cyan, ivory, steel, red, green, dark, brass, tau } from '../rendering/Art'
import { ghost } from '../time/Effects'

type Motion = (time: number) => void
type Shape = (time: number) => Block | undefined
export class TemporalObject {
  root: T.Group
  motions: Motion[] = []
  colliders: { body: Body; shape: Shape }[] = []
  view: number
  from = 0
  progress = 1
  duration = 0.86
  preview: T.Group
  shader: T.ShaderMaterial
  replicas: [T.Object3D, T.Object3D][] = []
  constructor(
    public r: Room,
    public data: Timeline,
  ) {
    this.root = r.k.group(r.scene)
    this.view = data.initialTime
    this.preview = r.k.group(r.scene)
    this.preview.visible = false
    this.shader = ghost(r.k)
    r.target(data.id, data.name, this.root, data.interactionRange)
  }
  collider(shape: Shape) {
    const b = shape(this.view)
    const body = this.r.physics.add(b ?? block(0, -40, 0, 1, 1, 1))
    this.colliders.push({ body, shape })
  }
  seal() {
    const sources: T.Object3D[] = []
    this.root.traverse((o) => sources.push(o))
    const copy = this.root.clone(true)
    let n = 0
    copy.traverse((o) => {
      this.replicas.push([sources[n++], o])
      if (o instanceof T.Mesh) {
        o.material = this.shader
        o.castShadow = false
      }
    })
    this.preview.add(copy)
    this.reset()
  }
  transformAtTime(time: number) {
    for (const fn of this.motions) fn(time)
  }
  updateVisuals() {
    this.transformAtTime(this.view)
  }
  updatePhysics() {
    for (const { body, shape } of this.colliders) {
      const b = shape(this.view)
      this.r.physics.move(body, b ?? body.box, !!b)
    }
  }
  reset() {
    this.view = this.data.currentTime
    this.progress = 1
    this.updateVisuals()
    this.updatePhysics()
  }
  start() {
    this.from = this.view
    this.progress = 0
  }
  update(dt: number) {
    if (this.progress < 1) {
      this.progress = Math.min(1, this.progress + dt / this.duration)
      let u = this.progress
      this.view = T.MathUtils.lerp(this.from, this.data.currentTime, u * u * (3 - 2 * u))
      this.updateVisuals()
    }
    this.updatePhysics()
  }
  show(delta: number, t: number) {
    this.preview.visible = !!delta
    if (!delta) return
    this.shader.uniforms.tint.value.setHex(delta > 0 ? amber : cyan)
    this.shader.uniforms.clock.value = t
    this.transformAtTime(this.data.currentTime + delta)
    for (const [a, b] of this.replicas) {
      b.position.copy(a.position)
      b.quaternion.copy(a.quaternion)
      b.scale.copy(a.scale)
      b.visible = a.visible
    }
    this.updateVisuals()
  }
}
function bridge(a: TemporalObject) {
  const { r, root: g, data } = a,
    { k, stage: s } = r
  const len = s === 4 ? 18 : s === 9 ? 9 : 10,
    first = s === 9 ? -1 : -2
  const count = s === 4 ? 12 : 8,
    d = len / count
  a.duration = 1.15
  for (let i = 0; i < count; i++) {
    const z = first - d * (i + 0.5),
      piece = k.group(g, 0, 0, z)
    k.box(piece, 0, -0.185, 0, 2.99, 0.36, d - 0.012, steel, 0.026)
    k.box(piece, 0, -0.02, 0, 2.87, 0.042, d - 0.06, green)
    for (let j = -6; j <= 6; j++) k.box(piece, j * 0.19, 0.004, 0, 0.028, 0.019, d - 0.085, steel)
    for (let j of [-1, 1]) {
      k.box(piece, j * 1.398, 0.009, 0, 0.082, 0.023, d - 0.08, k.basic(cyan))
      k.tube(piece, j * 1.29, 0.01, 0.23, 0.052, 0.026, dark, 'y', 8)
    }
    const drop = (t: number) => {
      const parts =
        s === 4
          ? t >= 5
            ? ((8 - t) * 4) / 3
            : t >= 3
              ? 4 + (5 - t) * 2
              : 8 + ((3 - t) * 4) / 3
          : count * (1 - t / data.maxTime)
      return T.MathUtils.clamp(i + 1 - parts, 0, 1)
    }
    a.motions.push((t) => {
      let u = drop(t)
      piece.position.y = -u * u * (0.94 + 2.9 * Math.abs(Math.sin(i * 4)))
      piece.position.x = u * 0.45 * Math.sin(i)
      piece.rotation.x = u * (0.43 + 0.5 * Math.sin(i * 7))
      piece.rotation.z = u * 0.49 * Math.cos(i)
    })
    a.collider((t) => (drop(t) < 0.035 ? block(0, -0.18, z, 3, 0.36, d) : undefined))
  }
  const head = k.group(g, 0, 0, first + 0.06)
  k.box(head, 0, 0.03, 0, 3.1, 0.065, 0.23, dark)
  k.stripes(head, 0, 0.067, 0, 3, 0.19).rotation.x = -Math.PI / 2
  k.label(head, 0, 0.093, 0.24, 2.1, 0.28, '◀　시간 복구　▶', '#64ffef', '#142b29', 0, true).rotation.x =
    -1.22
}
function plant(a: TemporalObject, x: number, y: number, z: number) {
  const { r, root: g, data } = a,
    k = r.k
  g.position.set(x, y, z)
  const tiny = r.stage === 10,
    sc = tiny ? 0.49 : 1
  const pot = k.group(g)
  pot.scale.setScalar(sc)
  k.tube(pot, 0, 0.35, 0, 0.52, 0.69, 0xb45e3e)
  k.tube(pot, 0, 0.63, 0, 0.584, 0.18, 0xe18e60)
  k.tube(pot, 0, 0.73, 0, 0.51, 0.048, 0x3f3020)
  k.tube(pot, 0, 0.26, 0, 0.525, 0.064, k.basic(amber))
  k.label(pot, 0, 0.46, 0.536, 0.56, 0.16, '관 리 식 물', '#20291d', '#ddd8b1')
  k.ao(g, 0, 0, 0, 2 * sc, 2 * sc)
  const h = r.stage === 5 ? 4 : tiny ? 6.5 : 14
  const tree = k.group(g, 0, 0.73 * sc, 0)
  k.tube(tree, 0, h / 2, 0, 0.143, h, 0x665335)
  for (let i = 0; i < 15; i++) {
    const base = k.group(tree, 0, 0.32 + (i * h) / 18, 0, i * 2.4)
    const branch = k.group(base)
    branch.rotation.z = -1.02
    const l = (0.69 + 0.35 * Math.sin(i * 5)) * (tiny ? 1 : 1.8)
    k.tube(branch, 0, l / 2, 0, 0.056, l, 0x695737)
    for (let j = 0; j < 6; j++) {
      const leaf = k.ball(
        branch,
        0.29 * Math.sin(j * 3),
        l + 0.35 * Math.cos(j),
        0.4 * Math.sin(j),
        0.46,
        [0x416834, 0x789647, 0x365839][(i + j) % 3],
      )
      leaf.scale.set(0.39, 0.55, 0.26)
      leaf.rotation.z = j
    }
    a.motions.push((t) =>
      base.scale.setScalar(Math.max(0.001, Math.min(1, (t / data.maxTime) * 3 - i / 9))),
    )
  }
  a.motions.push((t) => {
    const u = t / data.maxTime
    tree.scale.set(0.18 + 0.82 * u, 0.014 + 0.986 * u, 0.18 + 0.82 * u)
  })
  if (!tiny) a.collider(() => block(x, 0.38, z, 0.95, 0.76, 0.95))
  if (h > 5) {
    const roof = tiny ? 4.08 - y : 11.98
    // Chips follow the same path in either direction, including a partially reversed tree.
    for (let i = 0; i < 18; i++) {
      const shard = k.box(g, 0, 0, 0, 0.14 + (i % 3) * 0.09, 0.064, 0.17, 0xc9bda0)
      a.motions.push((t) => {
        const u = T.MathUtils.clamp((t / data.maxTime - 0.72) * 3.58, 0, 1)
        const rad = 0.34 + u * (0.81 + (i % 5) * 0.29)
        shard.visible = u > 0
        shard.position.set(
          Math.sin(i * 2.4) * rad,
          roof - 0.17 - (0.48 + (i % 3) * 0.39) * u * u,
          Math.cos(i * 2.4) * rad,
        )
        shard.rotation.set(u * i, u * 3, 0.1 + u * 1.06)
      })
    }
  }
}
function platform(a: TemporalObject, x: number, z: number) {
  const { r, root: g, data } = a,
    k = r.k
  const belt = data.id === 'belt',
    piston = data.objectType === 'piston'
  const height = (t: number) =>
    piston ? t * (data.id === 'C' ? 0.615 : 0.32) : belt ? 0 : 4 - 3.22 * (t / data.maxTime) ** 2
  const pos = (t: number) => (belt ? z - (10 * t) / 3 : z)
  const w = belt || piston ? 3 : 2.96
  const h = piston || belt ? 0.33 : 0.78
  const base = k.group(g)
  k.box(base, 0, -h / 2, 0, w, h, 2.989, belt ? dark : green, 0.042)
  for (let side of [-1, 1]) {
    k.box(base, side * 1.4, -h / 2, 0, 0.13, h, 2.993, steel)
    k.box(base, side * 1.29, 0.006, 0, 0.052, 0.018, 2.96, k.basic(belt ? amber : cyan))
  }
  for (let i = -6; i <= 6; i++) {
    if (belt) k.tube(base, 0, -0.071, i * 0.218, 0.086, 2.56, steel, 'x')
    else k.box(base, 0, 0, i * 0.22, 2.47, 0.018, 0.024, steel)
  }
  k.stripes(base, 0, -0.09, 1.504, w, 0.152)
  k.label(
    base,
    0,
    0.028,
    0,
    2.03,
    0.81,
    piston ? data.id : belt ? '↑ 운 송 ↑' : '↑ 탑 승 ↑',
    '#e8ebd7',
    '#1f3431',
  ).rotation.x = -Math.PI / 2
  if (!piston && !belt) {
    k.label(base, 0, -0.455, 1.505, 1.76, 0.409, '낙 하 주 의')
    for (let side of [-1, 1])
      k.box(base, side * 0.99, -0.46, 1.5, 0.17, 0.54, 0.04, brass).rotation.z = side * 0.6
  }
  if (piston) {
    k.tube(base, 0, -3.33, 0, 0.78, 6, k.mat(steel, 0.72, 0.29))
    k.tube(base, 0, -0.59, 0, 1.1, 0.3, dark)
  }
  a.motions.push((t) => base.position.set(x, height(t), pos(t)))
  a.collider((t) => block(x, height(t) - h / 2, pos(t), w, h, 2.99))
  a.duration = belt ? 2.35 : 1.38
}
function tank(a: TemporalObject, x: number, y: number, z: number) {
  const { r, root: g, data } = a,
    k = r.k
  g.position.set(x, y, z)
  const bomb = data.id === 'bomb',
    color = bomb ? red : green
  k.tube(g, 0, 1.16, 0, 0.53, 2.06, k.glass())
  for (const v of [0.22, 2.12]) {
    k.tube(g, 0, v, 0, 0.64, 0.41, color)
    k.tube(g, 0, v + 0.14, 0, 0.655, 0.066, steel)
  }
  for (let i = 0; i < 6; i++) {
    const u = (tau * (i + 0.5)) / 6
    k.tube(g, 0.543 * Math.sin(u), 1.16, 0.543 * Math.cos(u), 0.047, 1.63, steel)
  }
  const fluid = k.tube(g, 0, 0.46, 0, 0.466, 0.072, k.basic(bomb ? red : amber))
  k.ao(g, 0, 0, 0, 2.28, 2.28)
  const panel = k.group(g, 0, 1.51, 0.61)
  k.box(panel, 0, 0, 0, 1.14, 0.73, 0.14, dark, 0.045)
  k.label(
    panel,
    0,
    0.172,
    0.074,
    1.08,
    0.211,
    bomb ? '폭발 임계 03초' : data.name,
    '#eee9db',
    '#193831',
    0,
    true,
  )
  const digits = Array.from({ length: data.maxTime + 1 }, (_, i) =>
    k.label(
      panel,
      0,
      -0.123,
      0.079,
      0.93,
      0.288,
      i + ' / ' + data.maxTime + '초',
      bomb ? '#ff674a' : '#ffb369',
      '#191c1b',
      0,
      true,
    ),
  )
  if (bomb) {
    for (let i = 0; i < 4; i++) k.tube(g, -0.36 + i * 0.24, 1, 0.4, 0.115, 1.44, red)
    k.cable(
      g,
      [
        [-0.43, 1, 0.41],
        [-0.68, 1.6, 0.31],
        [0.2, 2.5, 0.24],
        [0.36, 1.94, 0.6],
      ],
      0.033,
      brass,
    )
  }
  a.motions.push((t) => {
    fluid.scale.y = 0.06 + (1.44 * t) / data.maxTime
    fluid.position.y = 0.423 + fluid.scale.y / 2
    digits.forEach((o, i) => (o.visible = Math.round(t) === i))
  })
  a.collider(() => block(x, y + 1.16, z, 1.07, 2.32, 1.11))
}
function fragments(a: TemporalObject, x: number, z: number) {
  const { r, root: g, data } = a,
    k = r.k,
    glass = data.id === 'glass',
    cam = data.id === 'cctv'
  g.position.set(x, 0, z)
  g.rotation.y = glass ? Math.PI / 2 : x > 0 ? -0.38 : 0.38
  const w = glass ? 5 : 1.88,
    h = glass ? 3 : 1.42,
    y = glass ? 1.6 : 1.42
  k.box(g, 0, 0.24, 0, w + 0.28, 0.49, 0.78, green, 0.035)
  for (let side of [-1, 1]) k.box(g, side * (w / 2 + 0.05), y, 0, 0.1, h + 0.1, 0.17, steel)
  k.box(g, 0, y + h / 2, 0, w + 0.2, 0.11, 0.15, dark)
  k.label(g, 0, 0.32, 0.408, w, 0.25, data.name, '#42eddb', '#1c2822', 0, true)
  for (let i = 0; i < 6; i++)
    for (let j = 0; j < 4; j++) {
      const part = k.box(
        g,
        0,
        0,
        0,
        w / 6 - 0.007,
        h / 4 - 0.006,
        0.09,
        glass ? k.glass() : cam ? dark : ivory,
      )
      const n = i * 13 + j * 7
      a.motions.push((t) => {
        const u = t / data.maxTime
        part.position.set(
          ((i - 2.5) * w) / 6 + 0.21 * u * Math.cos(n),
          T.MathUtils.lerp(y + ((j - 1.5) * h) / 4, 0.61 + 0.24 * Math.sin(n), u),
          u * (0.23 + 0.2 * Math.sin(n)),
        )
        part.rotation.z = u * n * 0.15
        part.rotation.x = u * Math.sin(n) * 1.6
      })
    }
  const lines = glass
    ? ['오늘 사용한 시간이 누구의 것이었는지', '생각해 보셨습니까?']
    : cam
      ? ['09:00:00  ● REC', '월요일 / 화요일 / 수요일', '동일 인물 · 동일 장소']
      : data.id === 'bill'
        ? ['정 산 원 장', '1,847회 × 9시간', '16,623 시간']
        : ['직 원 명 단', '000000  국장', '000001  정산원']
  const text = k.group(g, 0, y, 0.076)
  if (cam) archiveFilm(r, text, 0, 0.04, 1.83)
  else
    lines.forEach((l, i) =>
      k.label(text, 0, 0.32 - i * 0.336, 0, w * 0.96, 0.255, l, '#b2f5cc', '#1c302b', 0, true),
    )
  a.motions.push((t) => (text.visible = t < 0.1))
  a.collider((t) =>
    glass ? block(x, t < 1 ? 1.56 : 0.3, z, 0.58, t < 1 ? 3.12 : 0.6, w) : block(x, 1, z, w, 2, 0.65),
  )
}
function ice(a: TemporalObject, x: number, z: number) {
  const { r, root: g, data } = a,
    k = r.k,
    w = r.stage === 3 ? 3.54 : 1.68
  const mat = k.keep(
    new T.MeshPhysicalMaterial({
      color: 0xb5ebff,
      roughness: 0.24,
      metalness: 0.18,
      transparent: true,
      opacity: 0.83,
    }),
  )
  const cube = k.group(g, x, 0, z)
  k.box(cube, 0, 1.67, 0, w, 3.34, 1.64, mat, 0.14)
  for (let i = 0; i < 7; i++)
    k.box(cube, (i - 3) * w * 0.11, 1.65, 0.65, 0.048, 2.8, 0.08, k.glass()).rotation.z = 0.24
  k.label(cube, 0, 1.55, 0.837, w * 0.78, 0.36, '동 결', '#fcbb74', '#1c352d', 0, true)
  const scale = (t: number) => 1 - t / data.maxTime
  a.motions.push((t) => cube.scale.set(1, Math.max(0.008, scale(t)), 1))
  a.collider((t) =>
    scale(t) < 0.02 ? undefined : block(x, 1.67 * scale(t), z, w, 3.34 * scale(t), 1.64),
  )
}
function gate(a: TemporalObject) {
  const { r, root: g } = a,
    k = r.k
  const door = k.group(g)
  k.box(door, 0, 0, 0, 3.56, 3.62, 0.46, green)
  for (let j = -5; j <= 5; j++) k.box(door, 0, j * 0.313, 0.23, 3.56, 0.04, 0.04, dark)
  k.label(door, 0, 0.14, 0.27, 2.48, 0.65, '퇴 근 게 이 트', '#efe6c1', '#1b2823')
  k.stripes(door, 0, -1.66, 0.251, 3.56, 0.19)
  const height = (t: number) => 1.8 + (1 - t / 9) * 3.9
  a.motions.push((t) => door.position.set(0, height(t), r.end))
  a.collider((t) => block(0, height(t), r.end, 3.56, 3.62, 0.46))
  r.anim.push(() => {
    r.opened = 1 - a.view / 9
  })
}
export function objects(r: Room) {
  const s = r.stage,
    k = r.k
  const actors: Record<string, TemporalObject> = {}
  for (let data of Object.values(r.shift.targets)) {
    const a = (actors[data.id] = new TemporalObject(r, data))
    switch (data.objectType) {
      case 'bridge':
        bridge(a)
        break
      case 'plant':
        if (s === 10) plant(a, -1.18, 0.94, -0.48)
        else plant(a, 3.1, 0, -0.44)
        break
      case 'crate':
        platform(a, 0, s === 2 ? -5 : -13)
        break
      case 'belt':
        platform(a, 0, -3.49)
        break
      case 'piston':
        platform(a, 0, -1 - 'ABC'.indexOf(data.id) * 3)
        break
      case 'clock': {
        const c = clockFace(k, a.root, 2.61, 5.83, -11, 1.53)
        k.box(a.root, 2.61, 5.66, -11.28, 3.42, 3.44, 0.24, green)
        a.motions.push((t) => {
          c.hands[0].rotation.z = 1.57 - t * 0.37
          c.hands[1].rotation.z = -t * 1.57
          c.hands[2].rotation.z = -t * 6
        })
        a.collider(() => block(2.61, 5.66, -11.22, 3.42, 3.44, 0.46))
        break
      }
      case 'glass':
        fragments(a, -3.44, 3)
        break
      case 'ice':
        ice(a, s === 3 ? 0 : -3.14, -0.31)
        break
      case 'bomb':
        tank(a, -3.83, 0, 3.83)
        a.root.rotation.y = 1.27
        break
      case 'list':
        fragments(a, -3.1, 0.61)
        break
      case 'cctv':
        fragments(a, 3.1, 0.61)
        break
      case 'bill':
        fragments(a, -3.1, -7)
        break
      case 'tank':
        tank(a, 2.67, 0, -7)
        break
      case 'receiver':
        if (s === 4) {
          let i = 'ABC'.indexOf(data.id)
          tank(a, i === 1 ? -2.53 : 2.53, 0, [-0.45, -7, -13][i])
        } else tank(a, -2.51, 4, -11)
        break
      case 'safe':
        tank(a, 2.86, 0, 0.63)
        break
      case 'lift':
        tank(a, -1.56, 4, -20.91)
        break
      case 'gate':
        gate(a)
        break
    }
    a.seal()
  }
  return actors
}
