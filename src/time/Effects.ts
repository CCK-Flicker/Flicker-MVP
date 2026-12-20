import * as T from 'three'
import ghostShader from '../shaders/ghost.glsl?raw'
import { Kit, cyan, amber } from '../rendering/Art'
export function ghost(k: Kit) {
  return k.keep(
    new T.ShaderMaterial({
      transparent: true,
      depthWrite: false,
      uniforms: { tint: { value: new T.Color(cyan) }, clock: { value: 0 } },
      vertexShader:
        'varying vec3 eye; varying vec3 normalV; void main(){vec4 p=modelViewMatrix*vec4(position,1.); eye=-p.xyz;normalV=normalMatrix*normal;gl_Position=projectionMatrix*p;}',
      fragmentShader: ghostShader,
    }),
  )
}
export class Stream {
  group = new T.Group()
  particles: T.Mesh[] = []
  dest = new T.Vector3()
  mat = new T.MeshBasicMaterial({
    color: cyan,
    transparent: true,
    depthWrite: false,
    blending: T.AdditiveBlending,
  })
  left = 0
  inject = false
  constructor(k: Kit, scene: T.Scene) {
    k.keep(this.mat)
    scene.add(this.group)
    for (let i = 0; i < 80; i++) this.particles.push(k.ball(this.group, 0, 0, 0, 0.02, this.mat))
  }
  fire(hit: T.Vector3, forward: boolean) {
    this.dest.copy(hit)
    this.left = 0.68
    this.inject = forward
    this.mat.color.setHex(forward ? amber : cyan)
  }
  update(dt: number, cam: T.Camera) {
    this.left -= dt
    if (!(this.group.visible = this.left > 0)) return
    const muzzle = new T.Vector3(0.14, -0.105, -0.78).applyQuaternion(cam.quaternion).add(cam.position)
    this.mat.opacity = Math.min(0.92, this.left * 4)
    this.particles.forEach((m, i) => {
      const u = (i / 80 + this.left * (this.inject ? -1 : 1) * 1.8 + 2) % 1,
        a = 23 * u + this.left * 9 + (i % 3) * 2.09,
        r = (0.065 + 0.02 * Math.cos(i)) * Math.sin(u * Math.PI)
      m.position.lerpVectors(muzzle, this.dest, u)
      m.position.x += r * Math.cos(a)
      m.position.y += r * Math.sin(a)
      m.scale.setScalar(0.008 + u * 0.021)
    })
  }
}
