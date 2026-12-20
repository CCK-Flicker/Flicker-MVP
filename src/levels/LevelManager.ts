import { Room } from './Room'
import { equipment } from './Details'
import { office } from './Office'
import { facility } from './Facility'
import { objects } from '../objects/TemporalObject'
import { Shift } from '../time/TimeTransferSystem'
import { Stream } from '../time/Effects'
import { green, dark, red } from '../rendering/Art'
export function build(shift: Shift) {
  const room = new Room(shift),
    s = shift.stage
  if (!s || s === 10) office(room)
  facility(room)
  equipment(room)
  const { k, scene, fixed: f } = room
  if (s === 10) {
    room.panel('settle', '개인 근무 시간 9시간 반납', 0, 1.15, -8, '중앙 정산', green)
    room.panel('life', '생명 유지 전력 9시간 회수', -3.93, 1.15, -9.4, '생명 유지', red, 0.47)
    room.panel('auth', '관리자 생체 인증', 3.82, 1.15, -9.4, '생체 인증', green, -0.47)
    room.panel('route', '게이트에 예비 전력 9시간 전달', -2.42, 1.15, -13.7, '전력 공급')
    const panel = room.panel('manage', '게이트 관리 모드 활성화', 2.42, 1.15, -13.7, '게이트 관리')
    panel.visible = false
    room.anim.push(() => {
      panel.visible = shift.authenticated && shift.access
    })
    k.box(f, 0, 3.34, -9, 5.1, 2.4, 0.3, dark)
    ;['금일 업무 완료', '출근 09:00　 /　 현재 18:00', '근무 9시간　 /　 미정산 9시간'].forEach((l, i) =>
      k.label(f, 0, 4.04 - 0.69 * i, -8.825, 4.68, 0.46, l, '#c9f4c2', '#142a22', 0, true),
    )
  }
  if (s === 7)
    k.label(
      f,
      0,
      5.3,
      -15.46,
      6.78,
      0.43,
      '비밀번호는 귀하의 근무 완료 횟수입니다.',
      '#ecdcaa',
      '#19342b',
    )
  if (s === 8)
    for (let i = 0; i < 3; i++) {
      const beam = k.box(scene, 0, 1, -4.3 - i * 0.38, 4.2, 0.03, 0.025, k.basic(0x56eede, 0.51))
      room.anim.push((t) => {
        beam.position.y = 5.12 + Math.sin(3 * t + i * 0.39)
        beam.visible = t < 7
      })
    }
  const actors = objects(room),
    stream = new Stream(k, scene)
  k.batch(f)
  scene.updateMatrixWorld()
  return { room, actors, stream }
}
export type Level = ReturnType<typeof build>
