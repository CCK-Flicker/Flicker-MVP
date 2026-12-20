import * as T from 'three'
import { Kit, cyan, green, ivory, dark, steel, brass, amber, canvas, tau } from '../rendering/Art'
export function device(k: Kit, p: T.Object3D) {
  const g = k.group(p),
    chrome = k.mat(steel, 0.78, 0.28),
    enamel = k.mat(ivory, 0.34, 0.27)
  k.box(g, 0, -0.08, 0.016, 0.066, 0.16, 0.075, green, 0.013).rotation.x = -0.23
  for (let i = 0; i < 5; i++)
    k.box(g, 0, -0.06 - i * 0.017, 0.015 + i * 0.004, 0.068, 0.009, 0.077, dark, 0.004)
  k.box(g, 0, -0.063, -0.051, 0.018, 0.044, 0.013, brass, 0.004).rotation.x = 0.26
  k.box(g, 0, -0.085, -0.054, 0.02, 0.008, 0.075, chrome)
  k.box(g, 0, -0.024, -0.105, 0.153, 0.059, 0.34, green, 0.016)
  k.box(g, 0, 0.025, -0.011, 0.175, 0.129, 0.147, enamel, 0.026)
  k.box(g, 0, 0.018, 0.058, 0.142, 0.085, 0.02, green, 0.009)
  k.label(g, 0, -0.01, 0.069, 0.1, 0.016, '◷  시 간 관 리 국', '#e4d7ac')
  k.label(g, -0.088, 0.01, -0.005, 0.104, 0.042, 'T–01', '#14372a', '', -Math.PI / 2)
  k.tube(g, 0, 0.03, -0.247, 0.07, 0.085, chrome, 'z', 32)
  k.tube(g, 0, 0.03, -0.28, 0.08, 0.06, enamel, 'z', 32)
  k.tube(g, 0, 0.03, -0.327, 0.054, 0.048, dark, 'z')
  const rotor = k.group(g, 0, 0.03, -0.306)
  for (let i = 0; i < 12; i++) {
    const a = (tau * i) / 12
    k.box(
      rotor,
      0.075 * Math.sin(a),
      0.075 * Math.cos(a),
      0,
      0.015,
      0.019,
      0.035,
      i % 3 ? green : brass,
      0.003,
    ).rotation.z = -a
  }
  const glow = k.keep(new T.MeshBasicMaterial({ color: cyan, toneMapped: false }))
  k.ring(g, 0, 0.03, -0.253, 0.08, 0.006, glow)
  k.tube(g, 0, 0.047, -0.154, 0.052, 0.16, k.glass(), 'z', 32)
  const fluid = k.tube(g, 0, 0.047, -0.09, 0.043, 0.14, glow, 'z', 32)
  for (const x of [-1, 1]) {
    k.tube(g, x * 0.061, 0.079, -0.157, 0.006, 0.18, chrome, 'z')
    k.cable(
      g,
      [
        [x * 0.059, 0.02, 0.05],
        [x * 0.098, 0.013, -0.04],
        [x * 0.1, -0.012, -0.17],
        [x * 0.068, 0.017, -0.276],
      ],
      0.008,
      x < 0 ? brass : dark,
    )
    for (let i = 0; i < 4; i++) k.tube(g, x * 0.062, 0.04, -0.1 - i * 0.038, 0.011, 0.009, dark, 'z')
  }
  const dial = k.group(g, -0.061, 0.103, 0.036)
  dial.rotation.x = -0.43
  k.tube(dial, 0, 0, 0, 0.045, 0.033, chrome, 'z', 32)
  k.ring(dial, 0, 0, 0.017, 0.042, 0.004, brass)
  k.plane(
    dial,
    0,
    0,
    0.0175,
    0.08,
    0.08,
    k.art('pressure', () => {
      const c = canvas(256, 256)
      c.translate(128, 128)
      c.fillStyle = '#fff4cd'
      c.beginPath()
      c.arc(0, 0, 126, 0, tau)
      c.fill()
      for (let i = -12; i <= 12; i++) {
        c.save()
        c.rotate(i * 0.18)
        c.fillStyle = i > 9 ? '#a03121' : '#152016'
        c.fillRect(-2, -114, 5, i % 3 ? 14 : 26)
        c.restore()
      }
      c.fillStyle = '#282820'
      c.font = 'bold 28px monospace'
      c.fillText('SEC', -25, 61)
      return c
    }),
  )
  const needle = k.group(dial, 0, 0, 0.019)
  k.box(needle, 0, 0.014, 0, 0.002, 0.033, 0.001, 0xb32315)
  k.tube(needle, 0, 0, 0.001, 0.005, 0.004, dark, 'z')
  const knob = k.group(g, 0.049, 0.1, -0.02)
  k.tube(knob, 0, 0, 0, 0.028, 0.036, green)
  k.tube(knob, 0, 0.017, 0, 0.03, 0.008, chrome)
  k.box(knob, 0, 0.024, 0, 0.005, 0.006, 0.047, brass)
  const screen = k.plane(g, 0, 0.032, 0.069, 0.112, 0.041, k.basic(dark))
  return { g, glow, rotor, fluid, needle, knob, screen }
}
export class TimeDevice {
  scene = new T.Scene()
  k = new Kit()
  model = device(this.k, this.scene)
  value = 0
  pulse = 0
  forward = false
  digits = -1
  constructor(env: T.Texture) {
    this.scene.environment = env
    this.scene.environmentIntensity = 0.6
    const l = new T.DirectionalLight(0xffefd9, 2.4)
    l.position.set(-2, 3, 1)
    this.scene.add(l, new T.HemisphereLight(0xffffff, 0x987458, 1))
  }
  animate(dt: number, t: number, speed: number, battery: number, unit: number, aspect: number) {
    let { g, rotor, fluid, needle, knob, screen, glow } = this.model
    this.value += (battery - this.value) * (1 - Math.exp(-dt * 9))
    this.pulse = Math.max(0, this.pulse - dt * 1.7)
    const v = this.value / 10,
      bob = Math.sin(t * 10) * speed * 0.0018
    g.scale.setScalar(0.78)
    g.position.set(
      Math.min(0.261, aspect * 0.156) + bob,
      -0.185 + bob + Math.sin(t * 1.85) * 0.003 - Math.max(0, speed - 4.5) * 0.012,
      -0.463 + this.pulse * 0.038,
    )
    g.rotation.set(0.115 + this.pulse * 0.14, 0.29 + Math.cos(t * 2) * 0.012, -0.08 + bob)
    glow.color.setHex(this.pulse && this.forward ? amber : cyan)
    fluid.scale.y = 0.005 + 0.14 * v
    fluid.position.z = -0.086 - fluid.scale.y / 2
    rotor.rotation.z += dt * (0.22 + this.pulse * (this.forward ? 16 : -16))
    knob.rotation.y = unit * 0.62
    needle.rotation.z = 2.1 - 4.2 * v
    if (battery !== this.digits) {
      this.digits = battery
      screen.material = this.k.art(
        'screen' + battery,
        () => {
          const c = canvas(320, 108)
          c.fillStyle = '#0b1d1a'
          c.fillRect(0, 0, 320, 108)
          c.fillStyle = '#70ffde'
          c.font = 'bold 84px monospace'
          c.fillText(String(battery).padStart(2, '0') + '.0 s', 10, 84)
          return c
        },
        true,
      )
    }
  }
}
