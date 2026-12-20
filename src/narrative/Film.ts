import * as T from 'three'
import { Kit, green, ivory, steel, canvas, brass } from '../rendering/Art'
import type { Level } from '../levels/LevelManager'
import { clockFace } from '../levels/Room'
import { scripts } from './Story'
import type { Ending } from '../core/SaveManager'
import type { Sound } from '../core/Sound'
import { el } from '../ui/UI'
export class Film {
  t = 0
  scene = new T.Scene()
  k = new Kit()
  last = -1
  updateView: (t: number) => void
  duration = 13
  constructor(
    public e: Ending,
    public level: Level,
    public cam: T.PerspectiveCamera,
    public sound: Sound,
  ) {
    const { scene, k } = this
    scene.add(new T.HemisphereLight(0xffedcb, 0x955c3d, 2.1))
    const sun = new T.DirectionalLight(0xffca8c, 2.4)
    sun.position.set(4, 5, 2)
    scene.add(sun)
    const root = k.group(scene)
    sound.room(-1)
    sound.play('stamp')
    cam.fov = 60
    cam.updateProjectionMatrix()
    const { room } = level
    if (e === 'C') {
      this.duration = 14
      scene.background = new T.Color(0xffc690)
      scene.fog = new T.FogExp2(0xffc391, 0.038)
      const sky = k.plane(
        root,
        0,
        10,
        -44,
        160,
        85,
        k.art(
          'sky',
          () => {
            const c = canvas(),
              g = c.createLinearGradient(0, 0, 0, 512)
            g.addColorStop(0, '#3b687e')
            g.addColorStop(0.42, '#e59175')
            g.addColorStop(0.64, '#ffcf88')
            g.addColorStop(1, '#ffefc4')
            c.fillStyle = g
            c.fillRect(0, 0, 512, 512)
            return c
          },
          true,
        ),
      )
      ;(sky.material as T.MeshBasicMaterial).fog = false
      const star = k.ball(root, 0.55, 4.6, -21, 1.47, k.basic(0xffface))
      star.material = k.keep(new T.MeshBasicMaterial({ color: 0xffface, fog: false, toneMapped: false }))
      const halo = k.art(
        'halo',
        () => {
          const c = canvas(),
            g = c.createRadialGradient(256, 256, 34, 256, 256, 240)
          g.addColorStop(0, '#ffec99cf')
          g.addColorStop(0.32, '#ffa03255')
          g.addColorStop(1, '#ffc04500')
          c.fillStyle = g
          c.fillRect(0, 0, 512, 512)
          return c
        },
        true,
      )
      halo.depthWrite = false
      halo.blending = T.AdditiveBlending
      halo.alphaTest = 0.002
      k.plane(root, 0.55, 4.6, -19.2, 14, 14, halo)
      sun.castShadow = true
      sun.position.set(1.4, 9, -18)
      sun.target.position.set(-2, 0, -6)
      scene.add(sun.target)
      Object.assign(sun.shadow.camera, {
        left: -13,
        right: 13,
        top: 13,
        bottom: -13,
        near: 0.2,
        far: 38,
      })
      sun.shadow.camera.updateProjectionMatrix()
      sun.shadow.mapSize.setScalar(1024)
      sun.shadow.bias = -0.0005
      sun.intensity = 3.55
      k.box(root, 0, -0.16, -10, 80, 0.28, 72, 0x758346)
      for (let i = 0; i < 26; i++) {
        k.box(root, 0, -0.05, 2 - i * 1.41, 4.8, 0.13, 1.38, 0xc49b75)
        const m = k.ball(root, (i - 12) * 3, -2, -24 - Math.cos(i) * 3, 4 + 2 * Math.sin(i), 0x886c58)
        m.scale.y *= Math.abs(i - 12) < 3 ? 0.64 : 1.25
      }
      const leaves: T.Mesh[] = []
      for (let side of [-1, 1])
        for (let i = 0; i < 8; i++) {
          const x = side * (5.14 + Math.sin(i)),
            z = -i * 4,
            y = 4.68 + 0.76 * Math.sin(i * 3)
          k.ao(root, x, -0.016, z, 6.4, 7)
          for (let b = 0; b < 5; b++) {
            const branch = k.tube(
              root,
              x + 0.54 * Math.cos(b),
              3,
              z + 0.54 * Math.sin(b),
              0.089,
              2.56,
              0x563b28,
            )
            branch.rotation.z = -Math.cos(b) * 0.73
            branch.rotation.x = Math.sin(b) * 0.73
          }
          const leafGeo = k.geo('leaf', () => new T.OctahedronGeometry(0.21))
          for (let j = 0; j < 290; j++) {
            const a = j * 2.4,
              rad = 1.88 + Math.sin(j * 34) * 0.55,
              h = Math.sin(j * 1.67)
            const leaf = k.mesh(
              root,
              leafGeo,
              [0x85691e, 0xae8c24, 0xd18525, 0x6d762b][j % 4],
              x + Math.sin(a) * rad,
              y + 1.56 * h,
              z + Math.cos(a) * rad,
            )
            leaf.scale.set(1.22, 0.19, 0.66)
            leaf.rotation.set(j * 1.82, j * 3.44, i + j)
          }
          k.tube(root, x, 2, z, 0.22, 4, 0x553c2a)
          for (let j = 0; j < 15; j++) {
            const a = j * 2.4
            k.ball(
              root,
              x + Math.sin(a) * 1.26,
              y + Math.cos(j) * 0.91,
              z + Math.cos(a) * 1.3,
              0.93,
              [0x546532, 0x939643, 0xb88a35][j % 3],
            )
          }
          for (let j = 0; j < 36; j++)
            k.box(
              root,
              x + Math.sin(j * 13) * 1.14,
              0.14,
              z + Math.cos(j * 38) * 2,
              0.044,
              0.31,
              0.047,
              0x7b8937,
            ).rotation.z = j * 0.4
        }
      for (let i = 0; i < 68; i++) {
        const leaf = k.mesh(
          scene,
          k.geo('leaf', () => new T.OctahedronGeometry(0.21)),
          i % 2 ? 0xb09f41 : 0xd69732,
          0,
          0,
          0,
        )
        leaf.scale.set(0.34, 0.04, 0.18)
        leaves.push(leaf)
      }
      k.batch(root)
      this.updateView = (t) => {
        cam.position.set(0, 1.63, 2 - t * 0.55)
        cam.lookAt(0, 2.37, -20)
        leaves.forEach((o, i) => {
          o.position.set(3.2 * Math.sin(i + t * 0.47), 5 - ((i * 0.73 + t * 0.62) % 5), 1 - i * 0.32)
          o.rotation.set(i + t * 2, t + i, t * 1.72)
        })
        el('filmTitle').textContent = t >= 9 ? '18:00:0' + Math.min(4, Math.floor(t - 8)) : ''
      }
    } else if (e === 'B') {
      this.duration = 17
      const man = room.director!
      const twin = k.group(room.scene, 3.22, 0.73, -1.6)
      k.box(twin, 0, 0.3, 0, 0.68, 0.97, 0.43, green, 0.14)
      k.ball(twin, 0, 1, 0, 0.26, 0x926c4d)
      k.box(twin, 0, 0.53, 0.26, 0.32, 0.1, 0.03, ivory)
      k.box(twin, 0, 0.13, 0.76, 2, 0.16, 1.04, 0x875332)
      this.updateView = (t) => {
        const v = T.MathUtils.smoothstep(t, 11, 14)
        cam.position.set(2.17 + v * 1.11, 2.28, 0.29)
        cam.lookAt(1.05 + v * 2.15, 1.93 - 0.44 * v, -1.98)
        man.rotation.z = -Math.min(1.32, Math.max(0, t - 3.7) * 0.64)
        man.position.y = 0.86 - Math.min(0.33, Math.max(0, t - 3) * 0.15)
        man.children[2].scale.setScalar(0.25 + Math.min(0.042, t * 0.018))
        ;(man.children[2] as T.Mesh).material = k.mat(0xa59e8d)
        twin.rotation.x = T.MathUtils.clamp(1.11 - (t - 13) * 0.69, 0, 1.11)
        twin.visible = t >= 11
        el('filmTitle').textContent = t > 6 && t < 12 ? (t < 8 ? '000001' : '000000') : ''
        level.actors.gate.view = Math.min(9, Math.max(0, t - 3) * 4)
        level.actors.gate.updateVisuals()
      }
    } else {
      this.duration = 12
      scene.background = new T.Color(0x162721)
      const c = clockFace(k, root, 0, 2, 0, 1.78)
      const restart = k.art(
        'again',
        () => {
          const c = canvas(640, 440)
          c.fillStyle = '#0d2d20'
          c.fillRect(0, 0, 640, 440)
          c.fillStyle = '#acf3bd'
          c.font = 'bold 64px monospace'
          c.textAlign = 'center'
          c.fillText('09:00', 320, 154)
          c.font = 'bold 32px sans-serif'
          c.fillText('근무 완료 횟수 1,848회', 320, 254)
          c.fillText('최초 출근 안내 방송 재생 횟수 1,849회', 320, 320, 598)
          return c
        },
        true,
      )
      const elevator = k.group(scene, 0, 0, 0)
      for (let a of [-1, 1]) k.box(elevator, a * 1.4, 0, -0.4, 0.14, 20, 0.3, steel)
      const cabin = k.box(elevator, 0, 0, 0, 2.64, 2.6, 0.61, green)
      const pieces = Array.from({ length: 40 }, () => k.box(scene, 0, 0, 0, 0.29, 0.23, 0.32, brass))
      const cards = Array.from({ length: 7 }, (_, i) =>
        k.box(scene, 0, 0, -i * 1.42, 2.49, 0.2, 1.39, steel),
      )
      this.updateView = (t) => {
        if (t < 1.6) {
          level.actors.gate.transformAtTime(9 * Math.max(0, 1 - t))
          cam.position.set(0, 1.65, -10.68)
          cam.lookAt(0, 1.84, -15)
          return
        }
        cam.position.set(0, 2, 3.55)
        cam.lookAt(0, 2, 0)
        root.visible = t < 3
        c.hands[0].rotation.z = t * 2
        c.hands[1].rotation.z = t * 14
        elevator.visible = t >= 3 && t < 4.4
        cabin.position.y = 5 - (t - 3) * 4
        pieces.forEach((o, i) => {
          o.visible = t >= 4.4 && t < 5.8
          let a = (5.8 - t) * 2.4
          o.position.set(a * Math.cos(i), 2 + a * Math.sin(i), a * Math.cos(i * 12))
          o.rotation.x = a * i
        })
        if (t >= 5.8 && t < 7.62) {
          level.actors.plant.transformAtTime(9 - (t - 5.8) * 4.93)
          cam.position.set(-2.26, 1.95, 1.03)
          cam.lookAt(-1, 1.7, -0.48)
        }
        cards.forEach((o, i) => {
          o.visible = t >= 7.62 && t < 9.16
          o.position.y = 1 - Math.max(0, t - 7.62 - i * 0.075) ** 2 * 5
          o.rotation.x = Math.max(0, t - 7.62 - i * 0.075)
        })
        if (t > 9.16) {
          cam.position.set(0.03, 1.7, 0.67)
          cam.lookAt(0.27, 1.65, -0.45)
          room.monitor!.material = restart
          room.clockHands![0].rotation.z = Math.PI / 2
          room.director!.visible = false
          level.actors.plant.transformAtTime(0)
          room.wall!.position.y = 2.1
          el('filmTitle').textContent = ''
        }
      }
    }
  }
  tick(dt: number) {
    const t = (this.t += dt)
    const lines = scripts[this.e],
      i =
        this.e === 'A'
          ? t < 2
            ? 0
            : t < 9.16
              ? 1
              : 2
          : Math.min(lines.length - 1, Math.floor(t / 2.76))
    if (i !== this.last) {
      this.last = i
      el('sub').textContent = lines[i]
      this.sound.play(this.e === 'C' && i > 0 ? 'bird' : 'bell')
    }
    this.updateView(t)
    el('ui').style.boxShadow =
      'inset 0 0 0 100vw rgba(0,0,0,' + T.MathUtils.smoothstep(t, this.duration - 1, this.duration) + ')'
    if (this.e === 'B' || (this.e === 'A' && (t < 1.6 || (t >= 5.8 && t < 7.62) || t > 9.16)))
      return this.level.room.scene
    return this.scene
  }
  dispose() {
    el('ui').style.boxShadow = ''
    this.scene.traverse((m) => {
      if (m instanceof T.InstancedMesh) m.dispose()
      if (m instanceof T.DirectionalLight) m.shadow.dispose()
    })
    this.k.dispose()
  }
}
