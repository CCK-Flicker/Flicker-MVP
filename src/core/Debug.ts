import type { Game } from './Game'
import { pick } from '../player/Interaction'
import * as T from 'three'
export function debug(g: Game) {
  Object.assign(window, { dot: g, hit: () => pick(g.level, g.camera)?.target.id })
  const box = document.createElement('aside')
  box.id = 'debug'
  box.hidden = true
  document.body.append(box)
  const pre = document.createElement('pre')
  box.append(pre)
  let draw = false,
    overlay: T.LineSegments | undefined
  function btn(name: string, run: () => void) {
    const b = document.createElement('button')
    b.textContent = name
    b.onclick = run
    box.append(b)
  }
  for (let i = 0; i <= 10; i++) btn('B' + i, () => g.load(i))
  for (let e of ['A', 'B', 'C'] as const)
    btn(e, () => {
      g.load(10)
      g.end(e)
    })
  btn('충돌체', () => {
    draw = !draw
    if (overlay) overlay.visible = draw
  })
  btn('체크포인트 초기화', () => g.load(0))
  window.addEventListener(
    'keydown',
    (e) => {
      if (e.code === 'F3') {
        e.preventDefault()
        box.hidden = !box.hidden
        if (!box.hidden && document.pointerLockElement) g.pause()
      }
    },
    { signal: g.controller.signal },
  )
  g.controller.signal.addEventListener('abort', () => box.remove())
  g.developer = () => {
    if (!box.hidden)
      pre.textContent = [
        g.fps.toFixed(1) + ' FPS',
        g.physics.feet
          .toArray()
          .map((v) => v.toFixed(2))
          .join(', '),
        '배터리 ' + g.shift.battery,
        ...Object.values(g.shift.targets).map((o) => o.name + ' ' + o.currentTime),
        '해결 ' + g.shift.solved + ' / 버튼 ' + g.shift.pressed + ' / 관리자 ' + g.save.admin,
        g.save.docs.join(' '),
      ].join('\n')
    if (draw && g.mode === 'play') {
      const { vertices } = g.physics.world.debugRender()
      if (!overlay)
        overlay = new T.LineSegments(
          new T.BufferGeometry(),
          new T.LineBasicMaterial({ color: 0xff356a, depthTest: false }),
        )
      if (overlay.parent !== g.level.room.scene) g.level.room.scene.add(overlay)
      overlay.geometry.dispose()
      overlay.geometry = new T.BufferGeometry()
      overlay.geometry.setAttribute('position', new T.BufferAttribute(vertices, 3))
    }
  }
}
