import * as T from 'three'
import type { Room } from './Room'
import { canvas, steel, brass, green, ivory, dark, red, tau } from '../rendering/Art'

// Repeating punched film frames projected by repaired archive terminals.
export function archiveFilm(r: Room, p: T.Object3D, y: number, z: number, size: number, lab = false) {
  const { k } = r
  const frames: T.Material[] = []
  for (let n = 0; n < 6; n++) {
    const mat = k.art(
      'recording' + lab + n,
      () => {
        const c = canvas(512, 304)
        c.fillStyle = '#12201c'
        c.fillRect(0, 0, 512, 304)
        for (let i = 0; i < 10; i++) {
          c.fillStyle = i % 2 ? '#547564' : '#506c60'
          c.fillRect(i * 52, 0, 50, 200)
        }
        c.fillStyle = '#8da699'
        c.fillRect(0, 0, 512, 46)
        c.fillStyle = '#21342d'
        c.font = 'bold 22px monospace'
        c.fillText(lab ? 'R-00   /   000000    ● REC' : 'CCTV   /   09:00:0' + n + '    000001', 21, 31)
        c.fillStyle = '#18261f'
        c.fillRect(0, 201, 512, 103)
        c.fillStyle = '#96af99'
        c.fillRect(123, 65, 96, 83)
        c.fillStyle = '#263a30'
        c.fillRect(130, 73, 82, 61)
        c.fillRect(87, 193, 338, 16)
        c.fillStyle = '#bccead'
        c.fillRect(140, 162, 25, 25)
        c.save()
        c.translate(294, 193)
        c.rotate(-0.89 + 0.18 * n)
        c.fillStyle = '#263629'
        c.beginPath()
        c.ellipse(0, -45, 45, 51, 0, 0, tau)
        c.fill()
        c.fillStyle = '#26322a'
        c.beginPath()
        c.ellipse(0, -108, 26, 36, 0, 0, tau)
        c.fill()
        c.fillStyle = '#b6c7a6'
        c.fillRect(-24, -110, 48, 8)
        c.restore()
        c.fillStyle = '#b4cdb2'
        c.font = 'bold 22px sans-serif'
        c.fillText(
          lab
            ? '복제 원본   /   생체 정보 100% 일치'
            : '근무 ' + (1844 + Math.floor(n / 2)) + '일차   /   최초 출근',
          35,
          265,
        )
        for (let j = 0; j < 304; j += 4) {
          c.fillStyle = '#06140e44'
          c.fillRect(0, j, 512, 2)
        }
        return c
      },
      true,
    )
    frames.push(mat)
  }
  const screen = k.plane(p, 0, y, z, size, size * 0.593, frames[0])
  r.anim.push((t) => {
    screen.material = frames[Math.floor(t * 2) % frames.length]
  })
  return screen
}
export function equipment(r: Room) {
  const { fixed: f, k, stage: s, end: e, scene } = r
  if (s === 9) {
    const cab = k.group(scene, 0, 4, e - 3.79)
    k.box(cab, 0, 1.91, 0, 3.83, 3.9, 0.19, dark)
    archiveFilm(r, cab, 1.93, 0.12, 3.41, true)
    k.label(
      cab,
      0,
      3.27,
      0.127,
      2.91,
      0.229,
      '창립 연구 기록　/　열람 제한',
      '#ffdb82',
      '#152721',
      0,
      true,
    )
    for (let i = 0; i < 10; i++)
      k.box(f, 0, 7.75, e - i * 0.37, 3.87, 0.16, 0.34, i % 3 ? dark : k.basic(ivory))
  }
  if (s === 6) {
    // Across the observation glass every cubicle bears the same employee number.
    const window = k.group(f, 7.52, 3.11, -13, -Math.PI / 2)
    k.box(window, 0, 1.85, -0.05, 9.62, 5.8, 0.06, dark)
    for (let row = 0; row < 10; row++)
      for (let i = 0; i < 20; i++) {
        const x = i * 0.46 - 4.37,
          y = row * 0.52 - 0.38
        k.box(window, x, y, 0, 0.436, 0.49, 0.08, 0x53665e)
        k.box(window, x, y + 0.19, 0.053, 0.36, 0.029, 0.024, k.basic(0xace2be))
        k.box(window, x, y - 0.079, 0.082, 0.27, 0.13, 0.123, green)
        k.label(window, x, y + 0.074, 0.062, 0.396, 0.125, '000001', '#aed9bd', '#14251d', 0, true)
      }
    k.box(window, 0, 1.88, 0.18, 9.48, 5.66, 0.04, k.glass())
    k.label(window, 0, 4.84, 0.21, 6, 0.38, '반 복 실 험 동　/　관찰 구역', '#efdfbb', '#19251e')
  }
  if (s === 7) {
    for (let a of [-1, 1])
      for (let z of [-2.6, -7.1, -11.6]) {
        const rack = k.group(f, a * 6.46, 0, z, (-a * Math.PI) / 2)
        r.solid(a * 6.46, 2, z, 1.14, 4.55, 4.22)
        for (let i = 0; i < 7; i++) {
          k.box(rack, 0, i * 0.64, 0, 4.32, 0.09, 1.19, steel)
          for (let j = 0; j < 5; j++) {
            const x = -1.69 + j * 0.836
            k.box(
              rack,
              x,
              i * 0.64 + 0.3,
              0,
              0.78,
              0.53,
              1.05,
              [0x8f7958, 0xb39868, 0x8a937e][(i * j + 1) % 3],
            )
            k.box(rack, x, i * 0.64 + 0.32, 0.542, 0.34, 0.16, 0.034, ivory)
            k.box(rack, x, i * 0.64 + 0.35, 0.566, 0.24, 0.028, 0.017, 0x494939)
          }
        }
        for (let u of [-2.16, 2.16]) k.box(rack, u, 2.24, 0.55, 0.098, 4.54, 0.096, green)
        k.label(rack, 0, 4.72, 0.62, 3.58, 0.38, '폐기 대기　/　제 000001 호', '#e4e6cc', '#193c34')
      }
  }
  if ([1, 2, 3, 5].includes(s)) {
    const hz = s === 2 ? 5 : 0
    for (let a of [-1, 1]) {
      const bank = k.group(f, a * 5.69, hz, e + 2.33)
      const color = s === 3 ? 0x8dbaae : s === 5 ? 0x994a3d : green
      k.tube(bank, 0, 2.6, 0, 0.84, 5.2, color)
      k.ball(bank, 0, 5.2, 0, 0.84, steel).scale.y = 0.56
      for (let j = 0; j < 5; j++) k.tube(bank, 0, 1.12 * j + 0.27, 0, 0.892, 0.134, steel)
      k.cable(
        bank,
        [
          [0, 5.44, 0],
          [0, 6.48, 0],
          [a * 0.62, 6.9, 0],
          [a * 1.38, 6.9, 0],
        ],
        0.18,
        steel,
      )
      k.ao(bank, 0, 0, 0, 3.8, 3.8)
      k.label(
        bank,
        0,
        2.97,
        0.858,
        1.13,
        0.42,
        s === 3 ? '영하 18℃' : s === 5 ? '위 험' : 'T–0' + s,
        '#f2ecd4',
        '#1b2826',
      )
      r.solid(a * 5.69, hz + 2.6, e + 2.33, 1.62, 5.3, 1.62)
    }
  }
  if (s === 5) {
    for (let x of [-2.15, 2.15]) {
      const g = k.group(scene, x, 3.47, -0.69)
      k.tube(g, 0, 0.27, 0, 0.195, 0.19, dark)
      k.tube(g, 0, 0.06, 0, 0.143, 0.27, k.basic(red))
      k.tube(g, 0, 4, 0, 0.027, 7.4, steel)
      const b = k.box(g, 0, 0.03, 0, 0.31, 0.15, 0.08, k.basic(0xffc699))
      r.anim.push((t) => (b.rotation.y = t * 3))
    }
    k.label(f, 0, 4.32, -1, 4.1, 0.61, '폭 발 물 취 급 구 역', '#ffeece', '#8f342a')
  }
  if (s === 4) {
    for (let i = 0; i < 3; i++) {
      const z = [-0.45, -7, -13][i] + 1.49,
        a = i === 1 ? -1 : 1
      k.label(f, a * 3.4, 2.78, z, 2.6, 1.69, 'ABC'[i])
      for (let b of [2, 5.86]) {
        k.tube(f, a * b, -3, z - 0.166, 0.18, 12, steel)
        k.tube(f, a * b, -0.35, z - 0.166, 0.23, 0.35, brass)
      }
    }
  }
  if (s === 8 || s === 9) {
    const z = s === 8 ? -8 : -18
    k.box(f, 4.45, 0.036, z + 1.12, 2.64, 0.07, 2.58, green)
    k.stripes(f, 4.45, 0.074, z + 2.25, 2.64, 0.19).rotation.x = -Math.PI / 2
    k.label(
      f,
      4.45,
      0.081,
      z + 1.27,
      2.18,
      0.42,
      '제어실　↓',
      '#ffe3ab',
      '#1e4337',
      0,
      true,
    ).rotation.x = -Math.PI / 2
  }
}
