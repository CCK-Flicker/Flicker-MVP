export const titles = [
  '인사등록실',
  '원상복구',
  '추락의 역방향',
  '유통기한',
  '용량 초과',
  '안전제일',
  '균형',
  '폐기 대상',
  '인적 자원',
  '1,847번째 나',
  '국장실',
]
export const dept = [
  '총무과',
  '신입교육부',
  '시설관리부',
  '운송관리부',
  '자원분배부',
  '안전관리부',
  '시간연구부',
  '폐기물처리부',
  '인적자원부',
  '중앙시간저장소',
  '중앙정산부',
]
export const floorName = (i: number) => (i ? 'B' + String(i).padStart(2, '0') : '지상')
export const names: Record<string, string> = {
  bridge: '파손된 통로',
  plant: '화분',
  crate: '낙하 상자',
  clock: '벽시계',
  glass: '유리벽',
  ice: '얼음',
  belt: '컨베이어',
  bomb: '시한폭탄',
  tank: '저장 탱크',
  list: '불탄 직원 명단',
  cctv: '파손된 CCTV',
  bill: '파쇄된 정산 기록',
  safe: '보안 장치',
  lift: '중앙 승강기',
  gate: '퇴근 게이트',
  receiver: '시간 수용기',
}
export const records: Record<string, [string, string]> = {
  list: ['직원 명단', '000000 국장 · 000001 정산원. 총 직원 수 2명.'],
  cctv: ['CCTV 복원 영상', '서로 다른 날짜, 똑같은 책상과 커피. 매일 오전 9시 같은 사람이 눈을 뜬다.'],
  bill: ['개인 정산 기록', '근무 완료 1,847회 × 9시간. 누적 회수 시간 16,623시간.'],
  maintenance: [
    '정산 기록 뒷면 · 게이트 정비',
    '퇴근 게이트는 매 정산 직전 9초간 시험 개방됩니다. 관리자 인증 시 시간축 잠금 해제 가능.',
  ],
  research: [
    '창립 연구원 000000',
    '나의 과거를 복제했다. 매일 18시, 9시간을 회수하면 몸과 기억이 오전 9시로 돌아온다. 생체 정보는 나와 동일하다.',
  ],
}
export type Spec = [id: string, initial: number, max: number]
export const puzzles: Spec[][] = [
  [],
  [
    ['bridge', 5, 5],
    ['plant', 0, 5],
  ],
  [
    ['crate', 6, 6],
    ['clock', 0, 6],
  ],
  [
    ['glass', 8, 8],
    ['ice', 0, 5],
    ['belt', 0, 3],
  ],
  [
    ['bridge', 8, 8],
    ['A', 0, 3],
    ['B', 0, 2],
    ['C', 0, 3],
  ],
  [
    ['bridge', 7, 7],
    ['plant', 0, 3],
    ['ice', 0, 2],
    ['bomb', 0, 3],
  ],
  [
    ['A', 8, 8],
    ['B', 1, 8],
    ['C', 3, 8],
  ],
  [
    ['list', 4, 4],
    ['cctv', 5, 5],
    ['bill', 3, 3],
    ['tank', 0, 12],
  ],
  [['receiver', 0, 5]],
  [
    ['bridge', 6, 6],
    ['safe', 0, 4],
    ['crate', 3, 3],
    ['lift', 0, 10],
  ],
  [
    ['gate', 9, 9],
    ['plant', 0, 9],
  ],
]
export const upper = [0, 0, 4, 0, 0, 0, 3.1, 0, 4, 4, 0]
export const exits = [-10, -17, -16, -19, -25, -17, -18, -16, -15, -24, -15]
export const starts = [4, 5, 5, 6, 5, 5, 6, 5, -5, 6, 4]
