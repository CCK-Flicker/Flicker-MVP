import * as T from 'three'
import { RoomEnvironment } from 'three/examples/jsm/environments/RoomEnvironment.js'
import type { Quality } from '../core/SaveManager'
export class Renderer {
  gl: T.WebGLRenderer
  camera = new T.PerspectiveCamera(75, 1, 0.035, 150)
  overlay = new T.PerspectiveCamera(52, 1, 0.01, 4)
  env: T.WebGLRenderTarget
  tier = 2
  scale = 1
  constructor(public canvas: HTMLCanvasElement) {
    const r = (this.gl = new T.WebGLRenderer({
      canvas,
      antialias: true,
      powerPreference: 'high-performance',
    }))
    r.outputColorSpace = T.SRGBColorSpace
    r.toneMapping = T.ACESFilmicToneMapping
    r.toneMappingExposure = 1.17
    r.shadowMap.type = T.PCFSoftShadowMap
    r.autoClear = false
    const pm = new T.PMREMGenerator(r),
      room = new RoomEnvironment()
    this.env = pm.fromScene(room, 0.025)
    room.dispose()
    pm.dispose()
    this.camera.rotation.order = 'YXZ'
  }
  quality(q: Quality) {
    this.tier = ['낮음', '보통', '높음'].indexOf(q)
    this.gl.shadowMap.enabled = this.tier > 0
    this.scale = [0.75, 1, 1.35][this.tier]
    this.resize()
  }
  resize() {
    const w = innerWidth,
      h = innerHeight
    for (const c of [this.camera, this.overlay]) {
      c.aspect = w / h
      c.updateProjectionMatrix()
    }
    this.gl.setPixelRatio(Math.min(devicePixelRatio, this.scale))
    this.gl.setSize(w, h, false)
  }
  adjust(fps: number) {
    let target = Math.min(devicePixelRatio, [0.75, 1, 1.35][this.tier])
    const scale = T.MathUtils.clamp(this.scale + (fps < 35 ? -0.1 : fps > 57 ? 0.05 : 0), 0.65, target)
    if (scale !== this.scale) {
      this.scale = scale
      this.resize()
    }
  }
  lighting(scene: T.Scene, stage: number) {
    const office = stage === 0 || stage === 10,
      deep = [3, 5, 7, 9].includes(stage)
    scene.environment = this.env.texture
    scene.environmentIntensity = office ? 0.24 : deep ? 0.17 : 0.27
    scene.background = new T.Color(office ? 0x37382c : 0x344641)
    scene.fog = new T.FogExp2(office ? 0xa79369 : 0x728883, office ? 0.022 : deep ? 0.024 : 0.017)
    const key = new T.DirectionalLight(office ? 0xffdda1 : 0xfff6da, office ? 3.1 : deep ? 1.45 : 2.35)
    key.position.set(office ? 6 : 5, office ? 5 : 12, office ? 3 : -4)
    key.target.position.set(0, 0, office ? -2 : -9)
    const size = office ? 9 : 18
    Object.assign(key.shadow.camera, {
      left: -size,
      right: size,
      top: size,
      bottom: -size,
      near: 0.1,
      far: 50,
    })
    key.shadow.camera.updateProjectionMatrix()
    key.shadow.mapSize.setScalar(this.tier === 2 ? 2048 : 1024)
    key.shadow.normalBias = 0.018
    key.shadow.bias = -0.00025
    key.castShadow = true
    scene.add(
      key,
      key.target,
      new T.HemisphereLight(office ? 0xffefd4 : 0xe6fffa, 0x766956, office ? 1 : deep ? 0.68 : 1.05),
    )
    const light = new T.PointLight(office ? 0xffe4b4 : 0xc6fffb, office ? 11 : 42, office ? 8 : 16)
    light.position.set(office ? 1 : -3, office ? 3.3 : 5, office ? 1 : -6)
    scene.add(light)
    const fill = new T.PointLight(office ? 0x86b7af : 0xffc483, office ? 5 : 36, office ? 7 : 14)
    fill.position.set(office ? -2 : 3, office ? 2 : 6, office ? -2 : -16)
    scene.add(fill)
  }
  render(scene: T.Scene, device?: T.Scene) {
    const r = this.gl
    r.clear()
    r.render(scene, this.camera)
    if (device) {
      r.clearDepth()
      r.render(device, this.overlay)
    }
  }
  dispose() {
    this.gl.dispose()
    this.env.dispose()
  }
}
