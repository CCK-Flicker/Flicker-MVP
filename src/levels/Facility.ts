import { Room, poster, fixture, barrier } from './Room'
import { block } from '../physics/PhysicsWorld'
import { green, ivory, steel, dark, brass, red, tau } from '../rendering/Art'
import { dept, titles } from './levels'
function rail(r: Room, x: number, y: number, z: number, len: number) {
  const { fixed: f, k } = r
  for (let j = 0; j < 2; j++) k.tube(f, x, y + 0.54 + j * 0.47, z, 0.049, len, j ? brass : steel, 'z')
  for (let i = -len / 2; i <= len / 2; i += 1.5) k.tube(f, x, y + 0.5, z + i, 0.052, 1, steel)
  r.solid(x, y + 0.5, z, 0.1, 1, len)
}
export function deck(r: Room, a: number, b: number, y = 0, x = 0, w = 16) {
  const { k, fixed: f } = r,
    z = (a + b) / 2,
    len = b - a
  r.solid(x, y - 0.35, z, w, 0.7, len, dark)
  const nx = Math.ceil(w / 2),
    nz = Math.ceil(len / 2)
  for (let i = 0; i < nx; i++)
    for (let j = 0; j < nz; j++) {
      const px = x - w / 2 + ((i + 0.5) * w) / nx,
        pz = a + ((j + 0.5) * len) / nz
      k.box(
        f,
        px,
        y - 0.054,
        pz,
        w / nx - 0.016,
        0.11,
        len / nz - 0.016,
        (i + j) % 3 ? 0x908f83 : 0x9c9e93,
      )
    }
  if (!x) {
    for (let side of [-1, 1]) {
      k.box(f, side * 1.79, y + 0.003, z, 0.088, 0.007, len, 0xe4c376)
      k.box(f, side * 1.92, y + 0.003, z, 0.027, 0.008, len, ivory)
    }
    for (let p = a + 1.25; p < b; p += 3.25)
      for (let a of [-1, 1])
        k.box(f, a * 0.18, y + 0.004, p, 0.47, 0.008, 0.118, ivory).rotation.y = -a * 0.61
  }
  for (const edge of [a + 0.12, b - 0.12])
    k.stripes(f, x, y + 0.011, edge, w, 0.18).rotation.x = -Math.PI / 2
}
function storage(r: Room) {
  const { k, fixed: f } = r
  for (let i = 0; i < 48; i++) {
    const a = (i / 48) * tau,
      g = k.group(f, 14 * Math.sin(a), 0, -10 + 14 * Math.cos(a), a + Math.PI)
    if (Math.abs(Math.sin(a)) < 0.47) continue
    k.tube(g, 0, 6, -0.82, 0.84, 42, steel)
    for (let j = -1; j < 5; j++) {
      const y = j * 6
      k.tube(g, 0, y + 2.7, 0, 0.67, 5.4, k.basic([0x2c9787, 0x4dc9b1, 0x245951][(i + j + 1) % 3]))
      k.tube(g, 0, y + 0.3, 0, 0.84, 0.66, dark)
      for (let side of [-1, 1]) k.tube(g, side * 0.5, y + 3, 0.53, 0.093, 5.7, steel)
    }
    k.tube(g, 0, 21, 1.3, 0.44, 6, green)
  }
  for (let i = 0; i < 48; i++) {
    const a = i * 0.09 + 0.55,
      g = k.group(f, 11 * Math.sin(a), i * 0.22, -10 + 11 * Math.cos(a), a)
    k.box(g, 0, 0, 0, 1.02, 0.15, 2.9, steel)
    k.tube(g, 0, 0.52, 1.39, 0.04, 1, brass)
  }
  k.label(f, 0, 10, -23.01, 11.62, 2.42, '16,623 HOURS', '#93fae2', '#0b1d19', 0, true)
  k.label(f, 0, 8.12, -23.01, 7, 0.7, '누 적 회 수 시 간　 /　 000001')
}
function shell(r: Room) {
  const { k, stage: s, fixed: f, end: e, scene } = r
  const front = s === 0 || s === 10 ? -4 : 8
  const length = front - e,
    z = (front + e) / 2,
    hi = s === 9 ? 32 : 12
  if (s !== 0 && s !== 10) r.solid(0, 4, front + 0.12, 16, 13, 0.24, green)
  else {
    for (let a of [-1, 1]) r.solid(a * 6.5, 2, front, 3, 6, 0.34, green)
  }
  r.solid(0, hi + 0.25, z, 16, 0.5, length)
  k.box(f, 0, hi + 0.02, z, 22, 0.24, length + 2, dark).castShadow = false
  k.box(f, 0, -10, z, 32, 0.3, length, 0x141e1e)
  const sign = s ? String(s).padStart(2, '0') : '01'
  for (let side of [-1, 1]) {
    const x = side * 8
    r.solid(x, 1, z, 0.25, 26, length)
    if (s !== 9) {
      const g = k.group(f, x, 0, z, (-side * Math.PI) / 2)
      k.box(g, 0, 1, -0.2, length, 23, 0.34, dark)
      for (let i = 0; i < Math.ceil(length / 3); i++)
        for (let j = -3; j < 4; j++) {
          const u = -length / 2 + i * 3 + 1.5,
            v = 1.5 + j * 3
          k.box(
            g,
            u,
            v,
            0,
            2.973,
            2.974,
            0.16,
            j === 0 ? green : j === -1 ? 0x3d4f4d : (i + j) % 3 ? 0xb3b4a9 : 0xcac9bc,
          )
          if (j >= 0 && j <= 2)
            for (let a of [-1.24, 1.24])
              for (let b of [-1.24, 1.24]) k.tube(g, u + a, v + b, 0.075, 0.047, 0.023, steel, 'z', 8)
        }
      k.box(g, 0, 3.19, 0.092, length, 0.16, 0.032, green)
      k.label(g, 0, 5.42, 0.12, 5, 3.95, sign, '#25463d')
      k.label(g, 0, 2.06, 0.115, 6, 0.52, '시간은 만들 수도, 없앨 수도 없습니다.')
      if (side < 0) {
        const fan = k.group(scene, -7.74, 6.34, z + 6.2, Math.PI / 2)
        k.tube(fan, 0, 0, 0, 1.92, 0.18, dark, 'z', 48)
        k.ring(fan, 0, 0, 0.14, 1.84, 0.11, steel)
        const vanes = k.group(fan, 0, 0, 0.13)
        for (let i = 0; i < 9; i++) {
          const q = k.group(vanes)
          q.rotation.z = (i * tau) / 9
          k.box(q, 0, 0.96, 0, 0.52, 1.42, 0.085, steel, 0.035).rotation.y = 0.41
        }
        k.tube(fan, 0, 0, 0.22, 0.44, 0.26, green, 'z')
        for (let j = -6; j <= 6; j++)
          k.box(fan, j * 0.25, 0, 0.42, 0.024, 2 * Math.sqrt(3.4 - j * j * 0.0625), 0.04, dark)
        r.anim.push((t) => {
          vanes.rotation.z = t * 0.46
        })
      }
      for (let j = 0; j < 3; j++) {
        k.tube(
          f,
          x - side * 0.52,
          8.2 + j * 0.77,
          z,
          0.22 + j * 0.06,
          length,
          j === 1 ? green : steel,
          'z',
        )
        for (let u = e; u <= front; u += 3)
          k.tube(f, x - side * 0.52, 8.2 + j * 0.77, u, 0.274 + j * 0.06, 0.158, dark, 'z')
      }
      const z1 = e + 3
      for (let a of [-0.41, 0.41]) k.tube(f, x - side * 0.32, 4.7, z1 + a, 0.05, 10, brass)
      for (let v = 0.25; v < 10; v += 0.38) k.tube(f, x - side * 0.32, v, z1, 0.036, 0.88, brass, 'z')
    }
    for (let j = 0; j < 3; j++) k.tube(f, side * (5 + j * 0.61), -3 - j, z, 0.26, length, steel, 'z')
  }
  if (s === 9) storage(r)
  else {
    const control = k.group(f, 6.99, 5.74, z + 4, -Math.PI / 2)
    k.box(control, 0, 0, -0.51, 6.88, 3.35, 0.64, green)
    k.box(control, 0, 0, -0.151, 6.56, 2.66, 0.04, k.basic(0x639189))
    for (let i = -3; i <= 3; i++) k.box(control, i, 0, 0.52, 0.093, 2.77, 0.14, dark)
    k.box(control, 0, 0, 0.53, 6.56, 2.52, 0.034, k.glass())
    for (let v of [-1.48, 1.48]) k.box(control, 0, v, 0, 6.82, 0.39, 1.53, steel)
    k.label(control, 0, -1.44, 0.782, 3.2, 0.28, '통 합 관 제 실')
    for (let i = -2; i <= 2; i += 2) k.box(control, i, -0.8, 0.23, 0.84, 0.75, 0.38, dark)
  }
  for (let u = e + 1; u < front; u += 5) {
    if (s !== 9) {
      for (let y of [10, 11]) k.box(f, 0, y, u, 16, 0.14, 0.24, steel)
      for (let i = -8; i < 8; i++)
        k.box(f, i + 0.5, 10.5, u, 0.078, 1.41, 0.092, steel).rotation.z = i % 2 ? 0.785 : -0.785
      fixture(k, f, 0, 9.83, u, 5.4)
      k.cable(
        f,
        [
          [-7, 10, u],
          [-3, 8.94, u + 0.5],
          [3, 9.63, u],
          [7, 8.63, u - 0.3],
        ],
        0.047,
        dark,
      )
    }
    for (let a of [-1, 1]) k.box(f, a * 6.96, -3, u, 0.21, 0.17, 2.82, k.basic(red))
  }
  poster(k, f, -7.78, 1.84, front - 2.69, 1.83, Math.PI / 2)
  poster(k, f, 7.78, 2, front - 2.33, 1.54, -Math.PI / 2, true)
}
function exit(r: Room) {
  const { k, fixed: f, scene, end: z, stage: s, high: y, shift } = r
  for (let a of [-1, 1]) {
    r.solid(a * 4.93, y + 2.5, z, 6.26, 15, 0.6, 0xb2b5ac)
    k.box(f, a * 4.94, y + 1.42, z + 0.32, 6.24, 2.84, 0.08, green)
    k.box(f, a * 1.84, y + 1.91, z + 0.44, 0.39, 3.82, 0.65, steel, 0.053)
    k.box(f, a * 1.82, y + 1.86, z + 0.78, 0.103, 3.33, 0.05, k.basic(0xddebe1))
    k.tube(f, a * 6.9, y + 3, z + 0.54, 0.39, 12, steel)
    for (let j = 0; j < 5; j++) k.tube(f, a * 6.9, y + j * 2, z + 0.54, 0.47, 0.22, green)
  }
  r.solid(0, y + 7.7, z, 3.62, 8, 0.58, 0xb2b5ac)
  k.box(f, 0, y + 3.88, z + 0.4, 4.12, 0.55, 0.75, dark)
  k.label(
    f,
    0,
    y + 3.9,
    z + 0.8,
    3.55,
    0.38,
    s === 10 ? '퇴 근  전 용' : s === 9 ? '중 앙  승 강 기' : '↑　잔량 0초 검문소',
    '#e7f6db',
    '#16352b',
    0,
    true,
  )
  k.label(f, -4.4, y + 5.89, z + 0.32, 5.52, 4.85, String(s || 1).padStart(2, '0'), '#25463d')
  k.label(f, 4.26, y + 4.58, z + 0.32, 4.06, 0.84, s === 10 ? '퇴 근 정 산' : dept[s || 1], '#25463d')
  k.label(f, 4.22, y + 1.58, z + 0.38, 4.1, 0.36, '시 간 관 리 국　 /　' + titles[s || 1])
  const signal = k.box(scene, 0, y + 3.56, z + 0.78, 3.23, 0.1, 0.12, k.basic(red))
  r.anim.push(() => {
    signal.material = k.basic(shift.solved ? 0xa3f6b3 : red)
  })
  if (s !== 10) barrier(r, block(0, y + 1.8, z, 3.6, 3.6, 0.6), () => shift.solved, 'door')
  else {
    const scan = k.group(scene, 0, 0, z - 0.31)
    for (let i = 0; i < 12; i++)
      k.box(scan, 0, 0.14 + i * 0.295, 0, 3.59, 0.027, 0.025, k.basic(red, 0.66))
    const check = r.solid(0, 1.8, z - 0.33, 3.6, 3.6, 0.052)
    r.anim.push(() => {
      scan.visible = !shift.checkpoint
      r.physics.move(check, check.box, scan.visible)
    })
  }
  r.solid(0, y - 0.29, z - 2, 4, 0.58, 4, steel)
  for (let a of [-1, 1]) k.box(f, a * 1.94, y + 2, z - 2, 0.26, 4, 4, green)
  k.box(f, 0, y + 2, z - 4, 4, 4, 0.18, k.basic(s === 10 ? 0xffe7ab : 0xc1dbd1))
  r.solid(0, y + 2, z - 4, 4, 4, 0.18)
}
export function facility(r: Room) {
  const { stage: s, end: e, high: y, shift, k, fixed: f } = r
  shell(r)
  exit(r)
  if (!s || s === 10) {
    deck(r, e, -4)
    return
  }
  if (s === 1 || s === 4 || s === 5) {
    deck(r, -2, 8)
    deck(r, e, s === 4 ? -20 : -12)
    if (s === 4)
      for (let i = 0; i < 3; i++) {
        const z = [-0.45, -7, -13][i],
          a = i % 2 ? -1 : 1
        if (i) deck(r, z - 1.3, z + 1.3, 0, a * 2.65, 2.3)
        r.solid(a * 4.8, 2, z + 1.36, 6.2, 5, 0.22, green)
        k.stripes(f, a * 4.8, 1.1, z + 1.48, 6, 0.18)
      }
  } else if (s === 2 || s === 9) {
    if (s === 9) {
      deck(r, -1, 8)
      deck(r, -14.5, -10)
    } else deck(r, -6.5, 8)
    deck(r, e, s === 2 ? -6.5 : -14.5, 4, 0, s === 2 ? 16 : 5)
    if (s === 9) deck(r, -21, -14.5, 0, 4.75, 4.5)
    for (let a of [-1, 1])
      for (let j = 0; j < 2; j++) k.tube(f, a * 2.36, 0, (s === 2 ? -7 : -15) - j * 3, 0.13, 8, steel)
  } else if (s === 3) {
    deck(r, -2, 8)
    deck(r, e, -14.98)
    for (let a of [-1, 1]) r.solid(a * 4.88, 2, -0.3, 6.25, 4, 0.34, green)
  } else if (s === 6) {
    deck(r, 0.5, 8)
    deck(r, e, -8.5, y)
    for (const a of [-1, 1]) {
      r.solid(a * 4.8, 3, -4, 6.4, 10, 0.55, green)
      r.solid(a * 1.69, 1, -4, 0.16, 7.5, 9, 0x646e66)
      for (let j = 0; j < 3; j++) {
        const h = [0.96, 1.6, 2.46][j]
        k.box(f, a * 1.6, h, -1 - j * 3, 0.058, 0.083, 3, k.basic(0xffce76))
        k.label(
          f,
          a * 1.593,
          h + 0.4,
          -1 - j * 3,
          1.28,
          0.45,
          ['A / 03', 'B / 05', 'C / 04'][j],
          '#f6f1d5',
          '',
          -a * 1.57,
        )
      }
    }
    barrier(r, block(0, 3.58, -4, 3.2, 4.6, 0.47), () => shift.midway, 'mid')
  } else if (s === 8) {
    deck(r, e, 0, 4, -2.85, 10.3)
    deck(r, e, 0, 0, 5.15, 5.7)
    r.solid(0, 4, 0.12, 16, 10, 0.24, green)
    k.label(f, 1.66, 4.025, -7, 2.6, 0.62, '제어실　↓', '#f6e9b2', '#21453a').rotation.set(
      -Math.PI / 2,
      0,
      Math.PI / 2,
    )
  } else deck(r, e, 8)
  if (s === 8 || s === 9) {
    const z = s === 8 ? -8 : -18
    r.panel(
      'button',
      s === 8 ? '출구 개방' : '안전 잠금 해제',
      4.39,
      1.15,
      z,
      s === 8 ? '개 방' : '잠금 해제',
      green,
      -0.65,
    )
    k.label(f, 5.23, 2.24, z - 0.84, 3.2, 0.72, '↓　하층 제어실', '#f9d997', '#253d33', -0.66, true)
  }
  if (s === 7) r.panel('pin', '비밀번호 입력', -2.28, 1.15, -14.91, '인 증')
  if ([1, 3, 4, 5, 9].includes(s)) for (let a of [-1, 1]) rail(r, a * 6.63, 0, 3, 5.4)
}
