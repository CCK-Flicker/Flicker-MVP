import { describe, it, expect, vi } from 'vitest'
import { Shift } from '../src/time/TimeTransferSystem'
import { fresh, read, persist } from '../src/core/SaveManager'
import { PlayerHistory } from '../src/player/PlayerHistory'
import { Vector3 } from 'three'
const zone = { y: 4, z: 1 }
function send(s: Shift, id: string, delta: number, z = 1) {
  const before = s.total
  expect(s.transfer(id, delta, { y: 4, z }), id + ' ' + delta).toBe(true)
  expect(s.battery).toBeGreaterThanOrEqual(0)
  expect(s.battery).toBeLessThanOrEqual(s.capacity)
  expect(s.total).toBe(before)
  s.finish()
}
const make = (i: number) => new Shift(i, fresh())
describe('정수 시간 전송', () => {
  it('잔량, 한도, 대상 및 입력 오류를 원자적으로 거절', () => {
    const s = make(1)
    for (const [id, n] of [
      ['missing', -1],
      ['plant', 1],
      ['bridge', -6],
      ['bridge', 1],
      ['bridge', NaN],
      ['bridge', -1.1],
      ['bridge', 0],
    ] as const) {
      expect(s.transfer(id, n, zone)).toBe(false)
      expect(s.t('bridge')).toBe(5)
      expect(s.battery).toBe(0)
    }
  })
  it('한 번에 하나의 전송만 허용하고 초기화로 취소', () => {
    const s = make(1)
    expect(s.transfer('bridge', -2, zone)).toBe(true)
    expect(s.transfer('bridge', -2, zone)).toBe(false)
    const reset = s.reset()
    expect(reset.battery).toBe(0)
    expect(reset.t('bridge')).toBe(5)
    expect(s.checkpoint).toBe(false)
  })
  it('최대 용량과 최소 시간에서 자르고 초과 전송 거절', () => {
    const s = make(7)
    send(s, 'list', -4)
    send(s, 'cctv', -5)
    expect(s.quote('bill', -1, 5, zone)).toBe(-1)
    expect(s.transfer('bill', -3, zone)).toBe(false)
    send(s, 'bill', -1)
    expect(s.transfer('bill', -1, zone)).toBe(false)
    expect(s.battery).toBe(10)
  })
  it('독립적인 상태, 반복된 전송의 총량 보존', () => {
    const s = make(6)
    for (let i = 0; i < 1000; i++) {
      send(s, 'A', -1)
      send(s, 'B', 1)
      send(s, 'B', -1)
      send(s, 'A', 1)
    }
    expect(s.t('C')).toBe(3)
  })
})
describe('출근에서 지하 9층까지', () => {
  it('도장 후 장치 지급', () => {
    const s = make(0)
    expect(s.action('tool')).toBe(false)
    s.action('stamp')
    s.action('tool')
    expect(s.solved).toBe(true)
  })
  it('01 다리와 화분', () => {
    const s = make(1)
    send(s, 'bridge', -5)
    expect(s.solved).toBe(false)
    send(s, 'plant', 5)
    expect(s.solved).toBe(true)
  })
  it('02 낙하 상자와 벽시계', () => {
    const s = make(2)
    send(s, 'crate', -6)
    send(s, 'clock', 6)
    expect(s.solved).toBe(true)
  })
  it('03 결빙 중 벨트 차단', () => {
    const s = make(3)
    send(s, 'glass', -8)
    expect(s.transfer('belt', 3, zone)).toBe(false)
    send(s, 'ice', 5)
    send(s, 'belt', 3)
    expect(s.solved).toBe(true)
  })
  it('04 교각마다 복구하고 용량을 복귀', () => {
    const s = make(4)
    expect(s.capacity).toBe(3)
    send(s, 'bridge', -3)
    expect(s.transfer('B', 2, zone)).toBe(false)
    send(s, 'A', 3)
    expect(s.transfer('bridge', -2, zone)).toBe(false)
    send(s, 'bridge', -2, -6)
    send(s, 'B', 2, -6)
    send(s, 'bridge', -3, -12)
    send(s, 'C', 3, -12)
    expect(s.solved).toBe(true)
    expect(make(5).capacity).toBe(10)
  })
  it('05 2초까지 안전, 3초에서 사망 후 복원', () => {
    const s = make(5)
    send(s, 'bridge', -7)
    send(s, 'plant', 3)
    send(s, 'ice', 2)
    send(s, 'bomb', 2)
    expect(s.solved).toBe(true)
    send(s, 'plant', -1)
    send(s, 'bomb', 1)
    expect(s.dead).toBe(true)
    expect(s.reset().dead).toBe(false)
    expect(s.reset().t('bomb')).toBe(0)
  })
  it('06 차단벽 양쪽에서 B를 공유', () => {
    const s = make(6)
    send(s, 'A', -5)
    expect(s.midway).toBe(false)
    expect(s.transfer('C', 1, zone)).toBe(false)
    send(s, 'B', 5)
    expect(s.midway).toBe(true)
    s.crossed = true
    send(s, 'B', -1)
    expect(s.transfer('A', 1, zone)).toBe(false)
    send(s, 'C', 1)
    expect(s.solved).toBe(true)
  })
  it('07 정비 기록 저장과 암호 인증', () => {
    const s = make(7)
    expect(s.password('1847')).toBe(false)
    send(s, 'list', -4)
    send(s, 'cctv', -5)
    send(s, 'tank', 9)
    send(s, 'bill', -3)
    send(s, 'tank', 3)
    expect(s.save.docs).toContain('maintenance')
    expect(s.password('1848')).toBe(false)
    expect(s.password('1847')).toBe(true)
    expect(s.solved).toBe(true)
  })
  it('08 버튼과 1회성 개인 역행', () => {
    const s = make(8)
    s.action('button')
    expect(s.rewind()).toBe(true)
    expect(s.rewind()).toBe(false)
    send(s, 'receiver', 5)
    expect(s.solved).toBe(true)
  })
  it('09 회수와 주입 각각 14초, 삼중 잠금', () => {
    const s = make(9),
      total = s.total
    expect(s.action('button')).toBe(false)
    send(s, 'bridge', -6)
    send(s, 'safe', 4)
    send(s, 'crate', -3)
    send(s, 'lift', 5)
    expect(s.solved).toBe(false)
    s.action('button')
    s.rewind()
    send(s, 'lift', 5)
    expect(s.solved).toBe(true)
    expect(s.total).toBe(total)
  })
})
describe('정산실', () => {
  it('A 본인 정산', () => {
    const s = make(10)
    s.action('settle')
    expect(s.ending).toBe('A')
  })
  it('B 관리자만 예비 전력 회수 및 전달', () => {
    const s = make(10)
    expect(s.action('auth')).toBe(false)
    s.save.admin = true
    s.action('auth')
    s.action('life')
    expect(s.ending).toBeUndefined()
    s.action('route')
    expect(s.ending).toBe('B')
  })
  it('C 정비 기록과 관리자 인증 이후 초 단위 개방', () => {
    const s = make(10)
    s.save.admin = true
    s.action('auth')
    expect(s.action('manage')).toBe(false)
    expect(s.transfer('gate', -9, zone)).toBe(false)
    s.save.docs.push('maintenance')
    s.action('manage')
    send(s, 'gate', -9)
    expect(s.ending).toBeUndefined()
    expect(s.action('settle')).toBe(false)
    send(s, 'plant', 9)
    expect(s.ending).toBe('C')
  })
})
it('최근 300프레임만 역행하고 재기록을 차단', () => {
  const h = new PlayerHistory()
  expect(h.begin()).toBe(false)
  for (let i = 0; i < 420; i++) h.record(new Vector3(i, 0, 0), i, i / 2)
  expect(h.count).toBe(300)
  expect(h.begin()).toBe(true)
  let last
  while (h.active) {
    h.record(new Vector3(), 0, 0)
    last = h.next()
  }
  expect(last?.p.x).toBe(120)
  expect(last?.yaw).toBe(120)
  expect(h.begin()).toBe(false)
  expect(h.count).toBe(0)
})
it('스토리 플래그 및 결말을 저장하고 다시 읽기', () => {
  const data = new Map()
  vi.stubGlobal('localStorage', { setItem: data.set.bind(data), getItem: data.get.bind(data) })
  const save = fresh()
  save.admin = true
  save.docs.push('maintenance')
  save.endings.push('B')
  expect(persist(save)).toBe(true)
  expect(read()).toEqual(save)
  vi.unstubAllGlobals()
})
