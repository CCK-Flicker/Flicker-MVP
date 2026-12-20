import { Room, clockFace, fixture, poster, barrier } from './Room'
import { block } from '../physics/PhysicsWorld'
import { device } from '../player/TimeDevice'
import { canvas, mascot, ivory, dark, steel, green, red, brass } from '../rendering/Art'
export function office(room: Room) {
  const { scene, k, fixed: f, shift, stage: s } = room
  const boss = s === 10
  for (let a = -5; a < 5; a++)
    for (let j = -4; j < 6; j++)
      k.box(f, a + 0.5, -0.063, j + 0.5, 0.998, 0.125, 0.998, (a + j) % 2 ? 0x446351 : 0x506d5b)
  room.solid(0, -0.2, 1, 10, 0.4, 10)
  room.solid(0, 2, 6, 10, 4, 0.3, 0xc3bda8)
  room.solid(0, 4.35, 1, 10, 0.32, 10)
  for (let i = -5; i < 5; i++)
    for (let j = -4; j < 6; j++)
      k.box(f, i + 0.5, 4.14, j + 0.5, 0.988, 0.06, 0.989, 0xbdbba7).castShadow = false
  for (let x of [-2.5, 1.6]) for (let z of [-1.8, 2.8]) fixture(k, f, x, 3.95, z, 2.45)
  for (let a of [-1, 1]) {
    room.solid(a * 5, 2, 1, 0.24, 4.3, 10)
    k.box(f, a * 5, 0.68, 1, 0.27, 1.36, 10, green)
    k.box(f, a * 4.84, 1.36, 1, 0.12, 0.065, 10, 0x563b28)
    k.box(f, a * 4.84, 0.08, 1, 0.12, 0.16, 10, dark)
    if (a < 0) k.box(f, -5, 2.7, 1, 0.24, 2.84, 10, 0xd6c9ab)
  }
  k.box(f, 4.97, 2.66, 1, 0.1, 2.57, 10, k.basic(boss ? 0xe5c797 : 0xfff5cf))
  k.box(f, 4.97, 4.02, 1, 0.38, 0.34, 10, green)
  for (let z = -4; z <= 6; z += 1.25) k.box(f, 4.83, 2.66, z, 0.16, 2.56, 0.09, 0x625d50)
  for (let j = 0; j < 19; j++)
    k.box(f, 4.72, 1.5 + j * 0.134, 1, 0.16, 0.022, 10, 0xe4dab7).rotation.z = -0.18
  for (let z of [-3, 0, 3, 5]) k.tube(f, 4.64, 2.58, z, 0.009, 2.44, dark)
  const wall = barrier(
    room,
    block(0, 2.1, -4, 10, 4.2, 0.28),
    () => (boss ? shift.stamped : shift.solved),
    'office',
  )
  const clock = clockFace(k, wall, 0.26, 0.58, 0.22, 0.56)
  clock.hands[0].rotation.z = boss ? Math.PI : Math.PI / 2
  room.clockHands = clock.hands
  room.anim.push((t) => {
    clock.hands[2].rotation.z = (-Math.floor(t) * Math.PI) / 30
  })
  poster(k, wall, 2.6, 0.24, 0.21, 2.02)
  poster(k, wall, -2.8, 0.56, 0.21, 1.42, 0, true)
  k.label(wall, 0.27, -0.19, 0.23, 1.73, 0.245, '기 록  ·  보 존  ·  정 산', '#fbf1d6', '#284138')
  for (let i = -4; i <= 4; i += 2) {
    const left = i < 0,
      x = left ? -4.28 : 4.14,
      z = left ? i + 1 : i - 2.72
    const g = k.group(f, x, 0, z, left ? 1.57 : -1.57)
    const count = left ? 5 : 3
    room.solid(x, 0.65, z, 0.98, 1.32, 1.32)
    k.box(g, 0, 0.2 * count, 0, 1.32, 0.4 * count, 0.92, 0x4b594c, 0.022)
    for (let row = 0; row < count; row++)
      for (let side of [-0.32, 0.32]) {
        k.box(g, side, 0.22 + row * 0.39, 0.47, 0.61, 0.36, 0.06, 0x829182, 0.015)
        k.box(g, side, 0.3 + row * 0.39, 0.505, 0.28, 0.088, 0.02, brass)
        k.box(g, side, 0.3 + row * 0.39, 0.52, 0.23, 0.06, 0.017, ivory)
        k.box(g, side, 0.17 + row * 0.39, 0.53, 0.24, 0.042, 0.08, dark, 0.012)
      }
    for (let j = 0; j < 7; j++) {
      const h = 0.38 + 0.055 * Math.cos(j)
      k.box(
        g,
        -0.52 + j * 0.117,
        0.4 * count + h / 2,
        0.015,
        0.1,
        h,
        0.43,
        [green, 0x9d623f, 0xb5ad91][j % 3],
      )
      k.box(g, -0.52 + j * 0.117, 0.4 * count + 0.18, 0.234, 0.068, 0.175, 0.012, ivory)
    }
    k.ao(g, 0, 0, 0, 2.4, 1.85)
  }
  const desk = k.group(f, 0.26, 0, -0.62)
  room.solid(0.26, 0.46, -0.62, 3.94, 0.92, 1.6)
  k.box(desk, 0, 0.855, 0, 3.94, 0.135, 1.6, 0x875332, 0.035)
  k.box(desk, 0, 0.875, 0, 3.95, 0.016, 1.608, brass)
  k.box(desk, 0, 0.48, -0.56, 3.74, 0.68, 0.088, 0x563b28)
  k.ao(desk, 0, 0, 0, 6.6, 3.4)
  for (let x of [-1.39, 1.39]) {
    k.box(desk, x, 0.416, 0, 0.89, 0.82, 1.44, 0x563b28, 0.016)
    for (let j = 0; j < 3; j++) {
      k.box(desk, x, 0.187 + 0.25 * j, 0.725, 0.85, 0.218, 0.034, 0x875332, 0.012)
      k.box(desk, x, 0.22 + 0.25 * j, 0.758, 0.32, 0.035, 0.064, brass, 0.01)
    }
  }
  k.box(desk, 0, 0.929, 0.14, 2.34, 0.013, 1.13, 0x1e392d, 0.005)
  const pc = k.group(desk, 0, 0.94, -0.245, -0.08)
  k.ao(pc, 0, 0, 0, 1.7, 1.26)
  k.box(pc, 0, 0.091, 0, 1.17, 0.182, 0.78, 0xc2b99d, 0.029)
  k.box(pc, 0.27, 0.093, 0.394, 0.442, 0.092, 0.014, dark)
  k.box(pc, 0.27, 0.104, 0.404, 0.36, 0.012, 0.012, steel)
  k.box(pc, -0.42, 0.099, 0.402, 0.044, 0.035, 0.016, k.basic(0x8ff773))
  k.box(pc, 0, 0.222, 0, 0.72, 0.12, 0.54, 0x837b62, 0.034)
  k.box(pc, 0, 0.64, -0.21, 0.9, 0.7, 0.62, 0xaba689, 0.078)
  k.box(pc, 0, 0.656, 0.106, 1.096, 0.86, 0.49, 0xe3d9b8, 0.07)
  k.box(pc, 0, 0.694, 0.35, 0.95, 0.684, 0.065, 0x514f3f, 0.028)
  k.box(pc, 0, 0.694, 0.385, 0.911, 0.632, 0.041, 0x081d16, 0.019)
  const monitor = k.plane(
    pc,
    0,
    0.694,
    0.407,
    0.881,
    0.606,
    k.art(
      'crt',
      () => {
        const c = canvas(640, 440)
        const g = c.createRadialGradient(320, 220, 20, 320, 220, 390)
        g.addColorStop(0, '#24554a')
        g.addColorStop(1, '#051a17')
        c.fillStyle = g
        c.fillRect(0, 0, 640, 440)
        mascot(c, 320, 163, 112, '#74e9ac', '#143a2a')
        c.strokeStyle = '#3c926d'
        c.strokeRect(14, 14, 612, 412)
        c.fillStyle = '#a1f5be'
        c.font = 'bold 41px sans-serif'
        c.textAlign = 'center'
        c.fillText(boss ? '근무 시간 정산 중' : '첫 출근을 환영합니다', 320, 365)
        for (let y = 0; y < 440; y += 4) {
          c.fillStyle = '#0c1e1c55'
          c.fillRect(0, y, 640, 2)
        }
        return c
      },
      true,
    ),
  )
  room.monitor = monitor
  const counter = k.label(
    pc,
    0,
    0.439,
    0.411,
    0.83,
    0.047,
    '최초 출근 안내 방송 재생 횟수 1,848회',
    '#c7efb9',
    '#11392a',
    0,
    true,
  )
  room.anim.push((t) => {
    counter.visible = !boss && t > 6 && t < 12
  })
  for (let i = 0; i < 3; i++)
    k.tube(pc, 0.29 + 0.071 * i, 0.303, 0.365, 0.024, 0.04, i === 2 ? green : steel, 'z')
  for (let i = 0; i < 14; i++) k.box(pc, -0.536, 0.67, -0.06 + i * 0.02, 0.036, 0.36, 0.009, dark)
  k.label(pc, -0.314, 0.3, 0.356, 0.27, 0.057, '국유재산  018', '#30382a', '#c1b798')
  const keyboard = k.group(desk, 0, 0.957, 0.46, -0.075)
  k.box(keyboard, 0, 0, 0, 1.12, 0.061, 0.351, 0xc9c3a5, 0.016)
  for (let i = 0; i < 16; i++)
    for (let j = 0; j < 5; j++)
      k.box(
        keyboard,
        -0.494 + i * 0.066,
        0.043,
        -0.124 + j * 0.06,
        0.058,
        0.026,
        0.052,
        i === 15 || j === 0 ? 0x877e66 : ivory,
      )
  k.cable(
    desk,
    [
      [-0.28, 0.955, 0.32],
      [-0.62, 0.96, 0.15],
      [-0.71, 0.953, -0.34],
      [-0.42, 0.96, -0.52],
    ],
    0.011,
    dark,
  )
  const cup = k.group(desk, -0.886, 0.932, 0.274)
  k.tube(cup, 0, 0.133, 0, 0.113, 0.249, ivory)
  k.tube(cup, 0, 0.258, 0, 0.107, 0.007, k.basic(0x3d2418))
  k.ring(cup, -0.11, 0.139, 0, 0.067, 0.017, ivory)
  k.ao(cup, 0, 0.006, 0, 0.57, 0.49)
  for (let i = 0; i < 3; i++) {
    const steam = k.ball(cup, 0, 0, 0, 0.015, k.basic(ivory, 0.095))
    steam.scale.y = 0.064
    room.anim.push((t) => {
      steam.position.set(0.045 * Math.sin(t * 3 + i), 0.273 + ((i * 0.137 + t * 0.19) % 0.38), 0)
    })
  }
  for (let i = 0; i < 9; i++) {
    const q = k.group(desk, -1.487, 0.932 + i * 0.014, -0.29, 0.035 * Math.sin(i))
    k.box(q, 0, 0, 0, 0.595, 0.012, 0.73, i % 3 ? ivory : 0xb59f73)
  }
  const card = k.group(desk, -0.887, 0.945, 0.591, -0.18)
  k.box(card, 0, 0, 0, 0.405, 0.009, 0.22, ivory)
  k.label(card, 0, 0.007, 0, 0.38, 0.119, '사원증   000001', '#163832', '#eee8cc').rotation.x =
    -Math.PI / 2
  const stamp = k.group(scene, 1.652, 0.934, -0.904, -0.22)
  k.box(stamp, 0, 0.345, 0, 0.63, 0.69, 0.418, green, 0.057)
  k.box(stamp, 0, 0.46, 0.199, 0.575, 0.28, 0.061, 0xb7b8a3, 0.022)
  k.label(stamp, 0, 0.469, 0.232, 0.509, 0.132, boss ? '18 : 00' : '09 : 00', '#161b18', '#e4d5a8')
  k.box(stamp, 0, 0.209, 0.21, 0.43, 0.049, 0.066, dark)
  k.label(stamp, 0, 0.095, 0.218, 0.422, 0.089, boss ? '정 산' : '출 근', '#fae9bc')
  const plunger = k.tube(stamp, 0, 0.745, 0, 0.115, 0.11, red)
  if (!boss) {
    room.target('stamp', '출근 도장 찍기', stamp, 4)
    const tool = device(k, scene).g
    tool.position.set(1.46, 1.125, -0.15)
    tool.rotation.set(0, 1.25, 1.49)
    tool.scale.setScalar(1.68)
    room.target('tool', 'T-01 지급받기', tool, 4)
    room.anim.push(() => {
      tool.visible = !shift.equipped
      plunger.position.y = shift.stamped ? 0.706 : 0.745
    })
  } else {
    const man = (room.director = k.group(scene, 1.14, 0.86, -1.98))
    k.box(man, 0, 0.517, 0, 0.72, 0.95, 0.48, 0x191e1a, 0.13)
    k.ball(man, 0, 1.14, 0, 0.245, 0x2b251b).scale.y = 0.32
    k.ball(man, 0, 1.28, -0.01, 0.25, dark)
    k.box(man, 0, 0.557, 0.25, 0.088, 0.61, 0.03, 0x62362c)
    for (let side of [-1, 1]) {
      const sleeve = k.box(man, side * 0.39, 0.53, 0.063, 0.19, 0.72, 0.23, dark, 0.085)
      sleeve.rotation.z = side * 0.17
      const cuff = k.box(man, side * 0.37, 0.23, 0.26, 0.19, 0.21, 0.52, dark, 0.065)
      cuff.rotation.x = -0.24
      k.box(man, side * 0.121, 0.81, 0.253, 0.105, 0.29, 0.029, ivory, 0.01).rotation.z = -side * 0.51
      k.ball(man, side * 0.24, 1.14, 0, 0.046, 0x392c22)
    }
    k.box(man, 0, 1.151, 0.196, 0.42, 0.098, 0.089, 0x141617, 0.023)
    k.box(man, 0, 0.43, -0.39, 0.94, 1.51, 0.24, green, 0.097)
    k.box(f, 0.76, 1.53, -1.426, 2.66, 3, 0.03, k.glass())
    room.solid(0.77, 1.5, -1.74, 2.68, 3, 0.57)
    k.label(man, 0, 0.78, 0.26, 0.36, 0.096, '000000', '#332f26', '#ece4cd')
  }
}
