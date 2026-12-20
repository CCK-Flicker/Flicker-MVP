import * as T from 'three'
import { RoundedBoxGeometry } from 'three/examples/jsm/geometries/RoundedBoxGeometry.js'
export const ivory = 0xe8e4d8,
  green = 0x25463d,
  dark = 0x191c1b,
  cyan = 0x25d9cc,
  amber = 0xff963d,
  red = 0xc23b32,
  steel = 0x747c80,
  brass = 0xba9358
export const tau = Math.PI * 2
export type Ink = number | T.Material
export function canvas(w = 512, h = 512) {
  const el = document.createElement('canvas')
  el.width = w
  el.height = h
  return el.getContext('2d')!
}
export function mascot(
  c: CanvasRenderingContext2D,
  x: number,
  y: number,
  r: number,
  ink = '#163e35',
  face = '#fff3ce',
) {
  c.save()
  c.translate(x, y)
  c.scale(r / 100, r / 100)
  c.strokeStyle = ink
  c.lineWidth = 14
  c.lineCap = 'round'
  for (const s of [-1, 1]) {
    c.beginPath()
    c.moveTo(s * 48, 76)
    c.lineTo(s * 55, 128)
    c.lineTo(s * 79, 128)
    c.stroke()
    c.beginPath()
    c.moveTo(s * 77, 23)
    c.lineTo(s * 124, s === 1 ? -30 : 48)
    c.stroke()
  }
  c.fillStyle = face
  c.beginPath()
  c.arc(0, 0, 90, 0, tau)
  c.fill()
  c.stroke()
  c.lineWidth = 5
  for (let i = 0; i < 12; i++) {
    c.rotate(tau / 12)
    c.fillStyle = ink
    c.fillRect(-2, 70, 4, 9)
  }
  c.beginPath()
  c.moveTo(-34, -38)
  c.lineTo(0, -12)
  c.lineTo(38, -55)
  c.stroke()
  for (let i of [-1, 1]) {
    c.beginPath()
    c.ellipse(i * 29, 8, 6, 11, 0, 0, tau)
    c.fill()
  }
  c.beginPath()
  c.arc(0, 14, 33, 0.48, Math.PI - 0.48)
  c.stroke()
  c.restore()
}
export function texture(c: CanvasRenderingContext2D) {
  const t = new T.CanvasTexture(c.canvas)
  t.colorSpace = T.SRGBColorSpace
  t.anisotropy = 4
  return t
}
function grain(wood = false) {
  let c = canvas(),
    seed = 418
  const rand = () => (seed = (Math.imul(1664525, seed) + 1013904223) >>> 0) / 4294967296
  const pixels = c.createImageData(512, 512)
  for (let i = 0; i < pixels.data.length; i += 4) {
    const y = Math.floor(i / 2048),
      x = (i / 4) % 512
    let n =
      197 +
      rand() * 48 +
      (wood
        ? Math.sin(y * 0.76 + Math.sin(x * 0.02 + y * 0.07)) * 14
        : Math.sin(x * 0.07 + y * 0.03) * 3 + Math.cos(y * 0.13) * 3)
    pixels.data.set([n, n, n, 255], i)
  }
  c.putImageData(pixels, 0, 0)
  for (let i = 0; i < 1600; i++) {
    c.fillStyle = 'rgba(35,27,19,' + rand() * 0.18 + ')'
    c.fillRect(rand() * 512, rand() * 512, rand() * (wood ? 160 : 2), rand() * 2)
  }
  for (let i = 0; i < 85; i++) {
    const x = rand() * 512,
      y = rand() * 512,
      r = 1 + rand() * 84
    const g = c.createRadialGradient(x, y, 0, x, y, r)
    g.addColorStop(0, '#20150c12')
    g.addColorStop(1, '#20150c00')
    c.fillStyle = g
    c.fillRect(x - r, y - r, 2 * r, 2 * r)
  }
  const t = texture(c)
  t.wrapS = t.wrapT = T.RepeatWrapping
  return t
}
export class Kit {
  mats = new Map<string, T.Material>()
  geos = new Map<string, T.BufferGeometry>()
  maps = new Set<T.Texture>()
  noise = grain()
  wood = grain(true)
  constructor() {
    this.maps.add(this.noise)
    this.maps.add(this.wood)
  }
  mat(color: Ink, metal = 0.12, rough = 0.66) {
    if (typeof color !== 'number') return color
    const k = color + ':' + metal + ':' + rough
    if (!this.mats.has(k)) {
      const map = [0x875332, 0xab754d, 0x563b28].includes(color) ? this.wood : this.noise
      this.mats.set(
        k,
        new T.MeshStandardMaterial({
          color,
          map,
          metalness: metal,
          roughness: rough,
          roughnessMap: map,
          bumpMap: map,
          bumpScale: 0.002,
        }),
      )
    }
    return this.mats.get(k)!
  }
  basic(color: number, opacity = 1) {
    const key = 'light' + color + '/' + opacity
    if (!this.mats.has(key))
      this.mats.set(
        key,
        new T.MeshBasicMaterial({
          color,
          transparent: opacity < 1,
          opacity,
          depthWrite: opacity === 1,
          toneMapped: false,
        }),
      )
    return this.mats.get(key)!
  }
  keep<M extends T.Material>(m: M) {
    this.mats.set(m.uuid, m)
    return m
  }
  glass() {
    const k = 'glass'
    if (!this.mats.has(k))
      this.mats.set(
        k,
        new T.MeshStandardMaterial({
          color: 0x88ccc3,
          metalness: 0.48,
          roughness: 0.18,
          transparent: true,
          opacity: 0.27,
          depthWrite: false,
          side: T.DoubleSide,
        }),
      )
    return this.mats.get(k)!
  }
  group(parent: T.Object3D, x = 0, y = 0, z = 0, ry = 0) {
    const g = new T.Group()
    parent.add(g)
    g.position.set(x, y, z)
    g.rotation.y = ry
    return g
  }
  mesh(parent: T.Object3D, geo: T.BufferGeometry, ink: Ink, x: number, y: number, z: number) {
    const m = new T.Mesh(geo, this.mat(ink))
    m.position.set(x, y, z)
    m.castShadow = !m.material.transparent && !(m.material instanceof T.MeshBasicMaterial)
    m.receiveShadow = true
    parent.add(m)
    return m
  }
  geo(k: string, create: () => T.BufferGeometry) {
    if (!this.geos.has(k)) this.geos.set(k, create())
    return this.geos.get(k)!
  }
  box(p: T.Object3D, x: number, y: number, z: number, w: number, h: number, d: number, ink: Ink, b = 0) {
    const geo = b
      ? this.geo([w, h, d, b].join('/'), () => new RoundedBoxGeometry(w, h, d, 1, b))
      : this.geo('cube', () => new T.BoxGeometry())
    const m = this.mesh(p, geo, ink, x, y, z)
    if (!b) m.scale.set(w, h, d)
    return m
  }
  tube(
    p: T.Object3D,
    x: number,
    y: number,
    z: number,
    r: number,
    h: number,
    ink: Ink,
    axis = 'y',
    n = 16,
  ) {
    const m = this.mesh(
      p,
      this.geo('tube' + n, () => new T.CylinderGeometry(1, 1, 1, n)),
      ink,
      x,
      y,
      z,
    )
    m.scale.set(r, h, r)
    if (axis === 'x') m.rotation.z = Math.PI / 2
    if (axis === 'z') m.rotation.x = Math.PI / 2
    return m
  }
  ball(p: T.Object3D, x: number, y: number, z: number, r: number, ink: Ink) {
    const m = this.mesh(
      p,
      this.geo('ball', () => new T.SphereGeometry(1, 16, 10)),
      ink,
      x,
      y,
      z,
    )
    m.scale.setScalar(r)
    return m
  }
  ring(p: T.Object3D, x: number, y: number, z: number, r: number, s: number, ink: Ink) {
    return this.mesh(
      p,
      this.geo('ring' + r + '/' + s, () => new T.TorusGeometry(r, s, 8, 36)),
      ink,
      x,
      y,
      z,
    )
  }
  cable(p: T.Object3D, points: number[][], r: number, ink: Ink) {
    const path = new T.CatmullRomCurve3(points.map((q) => new T.Vector3(...q)))
    return this.mesh(
      p,
      this.geo('cord' + r + points.join(','), () => new T.TubeGeometry(path, 32, r, 8, false)),
      ink,
      0,
      0,
      0,
    )
  }
  art(key: string, draw: () => CanvasRenderingContext2D, lit = false) {
    if (!this.mats.has(key)) {
      const map = texture(draw())
      this.maps.add(map)
      const opt = { map, transparent: true, alphaTest: 0.04, depthWrite: true, side: T.DoubleSide }
      this.mats.set(
        key,
        lit
          ? new T.MeshBasicMaterial({ ...opt, toneMapped: false })
          : new T.MeshStandardMaterial({ ...opt, roughness: 0.78 }),
      )
    }
    return this.mats.get(key)!
  }
  plane(p: T.Object3D, x: number, y: number, z: number, w: number, h: number, m: Ink, ry = 0) {
    const a = this.mesh(
      p,
      this.geo('plane', () => new T.PlaneGeometry()),
      m,
      x,
      y,
      z,
    )
    a.scale.set(w, h, 1)
    a.rotation.y = ry
    a.castShadow = false
    return a
  }
  label(
    p: T.Object3D,
    x: number,
    y: number,
    z: number,
    w: number,
    h: number,
    txt: string,
    fg = '#ecead9',
    bg = '',
    ry = 0,
    lit = false,
  ) {
    return this.plane(
      p,
      x,
      y,
      z,
      w,
      h,
      this.art(
        [txt, fg, bg, lit, w / h].join('/'),
        () => {
          const c = canvas(Math.min(1536, Math.round((w / h) * 192)), 192)
          if (bg) {
            c.fillStyle = bg
            c.fillRect(0, 0, c.canvas.width, 192)
          }
          c.fillStyle = fg
          c.textAlign = 'center'
          c.textBaseline = 'middle'
          c.font = '900 142px "Noto Sans KR Variable", "Malgun Gothic", sans-serif'
          c.fillText(txt, c.canvas.width / 2, 91, c.canvas.width * 0.94)
          return c
        },
        lit,
      ),
      ry,
    )
  }
  ao(p: T.Object3D, x: number, y: number, z: number, w: number, d: number) {
    const mat = this.art(
      'ao',
      () => {
        const c = canvas(128, 128),
          g = c.createRadialGradient(64, 64, 2, 64, 64, 64)
        g.addColorStop(0, '#050701c9')
        g.addColorStop(0.56, '#0306025a')
        g.addColorStop(1, '#03050200')
        c.fillStyle = g
        c.fillRect(0, 0, 128, 128)
        return c
      },
      true,
    )
    mat.depthWrite = false
    const a = this.plane(p, x, y + 0.004, z, w, d, mat)
    a.rotation.x = -Math.PI / 2
    return a
  }
  stripes(p: T.Object3D, x: number, y: number, z: number, w: number, h: number) {
    const m = this.art('stripes' + w / h, () => {
      let c = canvas(1024, 64)
      c.fillStyle = '#dfad54'
      c.fillRect(0, 0, 1024, 64)
      c.fillStyle = '#21251e'
      const s = Math.min(128, (1024 * h) / w)
      for (let i = -2; i < 1024 / s + 1; i += 2) {
        c.beginPath()
        c.moveTo(i * s, 0)
        c.lineTo((i + 1) * s, 0)
        c.lineTo((i + 2) * s, 64)
        c.lineTo((i + 1) * s, 64)
        c.fill()
      }
      return c
    })
    return this.plane(p, x, y, z, w, h, m)
  }
  batch(root: T.Group) {
    root.updateWorldMatrix(true, true)
    const inv = root.matrixWorld.clone().invert(),
      sets = new Map<string, T.Mesh[]>()
    root.traverse((obj) => {
      if (obj instanceof T.Mesh && !obj.material.transparent) {
        const key = obj.geometry.uuid + obj.material.uuid + obj.castShadow
        if (!sets.has(key)) sets.set(key, [])
        sets.get(key)!.push(obj)
      }
    })
    for (let group of sets.values()) {
      if (group.length < 3) continue
      const first = group[0],
        m = new T.InstancedMesh(first.geometry, first.material, group.length)
      m.castShadow = first.castShadow
      m.receiveShadow = true
      group.forEach((obj, i) => {
        m.setMatrixAt(i, new T.Matrix4().multiplyMatrices(inv, obj.matrixWorld))
        obj.removeFromParent()
      })
      root.add(m)
    }
  }
  dispose() {
    for (let g of this.geos.values()) g.dispose()
    for (let mat of this.mats.values()) mat.dispose()
    for (let map of this.maps) map.dispose()
  }
}
