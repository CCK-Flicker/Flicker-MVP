import { dept, floorName, titles, records } from '../levels/levels'
import type { Save, Ending } from '../core/SaveManager'
import { endings, objective } from '../narrative/Story'
import type { Shift } from '../time/TimeTransferSystem'
export const el = (id: string) => document.getElementById(id)!
const logo =
  '<svg viewBox="0 0 60 60" fill="none" stroke="currentColor" stroke-width="3.6"><circle cx="30" cy="30" r="26"/><path d="M16 15h28M16 45h28M20 15c0 11 8 10 10 15 2-5 10-4 10-15M20 45c0-11 8-10 10-15 2 5 10 4 10 15M7 30h10M43 30h10"/><path d="M25 20h10l-5 5zM25 41h10l-5-5z" fill="currentColor" stroke="none"/></svg>'
const paths: Record<string, string> = {
  start: 'M4 21V3h12v4M16 17v4H4M9 12h13m-4-4 4 4-4 4',
  resume: 'M3 10a9 9 0 1 1 2 8M3 4v6h6m3-3v6l4 2',
  card: 'M3 4h18v16H3zM7 9h10M7 13h10M7 17h6',
  settings: 'M3 7h5m4 0h9M3 17h9m4 0h5M8 4h4v6H8zM12 14h4v6h-4z',
  exit: 'M12 2v10M6 5a9 9 0 1 0 12 0',
  back: 'M20 12H4m7-7-7 7 7 7',
}
const icon = (key: string) =>
  '<svg viewBox="0 0 24 24" stroke="currentColor" fill="none" stroke-width="1.65" stroke-linejoin="round" stroke-linecap="round"><path d="' +
  (paths[key] ?? paths.start) +
  '"/></svg>'
const button = (id: string, txt: string, primary = false, disabled = false) =>
  '<button data-act="' +
  id +
  '" class="' +
  (primary ? 'primary' : '') +
  '" ' +
  (disabled ? 'disabled' : '') +
  '>' +
  icon(id) +
  '<b>' +
  txt +
  '</b><em>→</em></button>'
const header = (txt: string) =>
  '<header>' + logo + '<strong>시간 관리국</strong><i></i>' + txt + '</header>'
export class UI {
  main = el('ui')
  constructor(public save: Save) {}
  set(html: string, style = 'modal') {
    this.main.className = style
    this.main.innerHTML = html
  }
  home() {
    let s = this.save
    this.set(
      `<div class="brand">${logo}<div>시간 관리국 <small>인사관리시스템</small></div></div>
 <section class="home"><div class="title"><h1>시간 관리국</h1><h2>DEPARTMENT OF TIME</h2></div>
 <nav>${button('start', '신규 출근', !s.shifts)}${button('resume', '이어서 근무', !!s.shifts, !s.shifts)}${button('card', '업무 기록')}${button('settings', '환경설정')}${button('exit', '게임 종료')}</nav></section>
 <div class="bottom">T–01　 /　 인사등록실 <i></i> 제 1 호기</div>
 <div class="time"><b></b> 출근 대기　 <strong>09:00</strong></div>`,
      'menu',
    )
  }
  panel(name: string, body: string) {
    this.set('<section class="panel">' + header(name) + body + '</section>')
  }
  pause() {
    this.panel(
      '근무 일시정지',
      '<h3>일시정지</h3>' +
        button('back', '계속 근무', true) +
        button('reset', '현재 층 초기화') +
        button('card', '사원증과 기록') +
        button('settings', '환경설정') +
        button('home', '메인 화면'),
    )
  }
  card() {
    const s = this.save,
      late = s.docs.includes('bill')
    this.panel(
      '인사 기록부',
      `<div class="badge"><div class="seal">${logo}<small>시간 관리국</small></div><div><small>사 원 증　 /　 ${dept[s.stage]}</small><h3>000001</h3>${s.admin ? '관리자 인증 보유' : '일반 직원'}　·　근속 0일　·　퇴근 ${+s.endings.includes('C')}회</div></div>
 <p>${floorName(s.stage)}　${titles[s.stage]}　 /　 근무 ${Math.floor(s.seconds / 60)}분　 /　 사망 ${s.deaths}회</p>
 <p>출근 ${s.shifts}회　·　완료한 층 ${s.completed.filter((n) => n > 0).length} / 10${late ? '　·　누적 16,623시간' : ''}</p>
 <h4>보관 기록　${s.docs.length}</h4>
 ${s.docs.map((id) => '<details><summary>' + records[id][0] + '</summary>' + records[id][1] + '</details>').join('') || '<p>아직 복원한 문서가 없습니다.</p>'}
 <h4>결말　${s.endings.length} / 3</h4><p>${(['A', 'B', 'C'] as Ending[]).map((e) => e + '　' + (s.endings.includes(e) ? endings[e][0] : '미확인')).join('　　 ')}</p>
 ${s.endings.length ? button('return', '최종 정산실 재진입') : ''}${button('back', '돌아가기', true)}`,
    )
  }
  settings() {
    const s = this.save
    this.panel(
      '시설 환경설정',
      `<h3>환경설정</h3><label>그래픽 품질<select id="quality">${['낮음', '보통', '높음'].map((q) => '<option ' + (q === s.quality ? 'selected' : '') + '>' + q + '</option>').join('')}</select></label>
 <label>마우스 감도<input id="sensitivity" type="range" min=".25" max="2" step=".05" value="${s.sensitivity}"></label>
 <label>전체 음량<input id="volume" type="range" min="0" max="1" step=".01" value="${s.volume}"></label><label>음소거<input id="mute" type="checkbox" ${s.mute ? 'checked' : ''}></label>
 <p>WASD 이동　·　Shift 달리기　·　Space 점프<br>좌클릭 회수　·　우클릭 주입　·　휠 단위 조정<br>E 상호작용　·　Q 자기 역행　·　R 층 초기화<br>Tab 사원증　·　Esc 일시정지</p>
 ${button('erase', '저장 기록 삭제')}${button('back', '돌아가기', true)}`,
    )
  }
  pin() {
    this.panel(
      '출입 통제',
      '<h3>근무 이력 조회</h3><p>비밀번호는 귀하의 근무 완료 횟수입니다.</p><input id="code" inputmode="numeric" maxlength="4" autocomplete="off" placeholder="····"><p id="result"></p>' +
        button('submit', '인증', true) +
        button('back', '돌아가기'),
    )
    el('code').focus()
  }
  hud() {
    this.set(
      '<div id="mission"></div><div id="aim"></div><div id="target"></div><div id="battery"></div><div id="sub"></div><div id="notice"></div><div id="help"></div><div id="flash"></div>',
      'hud',
    )
  }
  update(shift: Shift, unit: number, history: number, focus: string, bad: boolean) {
    const s = shift.stage
    this.html(
      'mission',
      '<small>' +
        floorName(s) +
        '　·　' +
        dept[s] +
        '</small><strong>' +
        titles[s] +
        '</strong><div>' +
        objective(shift) +
        '</div>',
    )
    this.html('target', focus)
    el('aim').className = bad ? 'bad' : focus ? 'active' : ''
    this.html(
      'battery',
      !shift.equipped
        ? ''
        : '<small>T–01　 /　저장 시간</small><div><strong>' +
            String(shift.battery).padStart(2, '0') +
            '</strong> / ' +
            shift.capacity +
            ' 초　　<span>휠　' +
            unit +
            '초</span></div><div class="meter">' +
            Array.from(
              { length: shift.capacity },
              (_, i) => '<i class="' + (i < shift.battery ? 'full' : '') + '"></i>',
            ).join('') +
            '</div>' +
            (s === 8 || s === 9
              ? '<small>Q　자기 역행　' +
                (!shift.personal
                  ? '소진'
                  : history === 300
                    ? '준비 완료'
                    : (history / 60).toFixed(1) + ' / 5초') +
                '</small>'
              : ''),
    )
    this.html(
      'help',
      !s
        ? 'WASD 이동　 마우스 시점　 E 상호작용　 Tab 사원증　 Esc 정지'
        : s < 3
          ? '좌클릭 회수　 우클릭 주입　 휠 단위　 Space 점프　 R 초기화　 Tab 사원증'
          : 'R 초기화　 Tab 기록　 Esc 정지',
    )
  }
  html(id: string, html: string) {
    const node = el(id)
    if (node && node.dataset.last !== html) {
      node.innerHTML = html
      node.dataset.last = html
    }
  }
  ending(e: Ending) {
    const [title, line, stats] = endings[e]
    this.panel(
      '결말 ' + e,
      `<h3>${title}</h3><p>${stats}</p><h4>${line}</h4>${button('return', '최종 정산실 재진입', true)}${button('home', '메인 화면')}`,
    )
  }
}
