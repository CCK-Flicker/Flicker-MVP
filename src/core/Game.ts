import * as T from 'three'
import { Renderer } from '../rendering/Renderer'
import { build, type Level } from '../levels/LevelManager'
import { Shift } from '../time/TimeTransferSystem'
import { TimeDevice } from '../player/TimeDevice'
import { PlayerHistory } from '../player/PlayerHistory'
import { pick } from '../player/Interaction'
import { STEP } from '../physics/PhysicsWorld'
import { discover, fresh, read, persist, type Quality, type Ending } from './SaveManager'
import { UI, el } from '../ui/UI'
import { Sound } from './Sound'
import { Film } from '../narrative/Film'
import { records } from '../levels/levels'
import { intros, research } from '../narrative/Story'
type Mode =
  'menu' | 'play' | 'paused' | 'pin' | 'card' | 'settings' | 'exit' | 'end' | 'film' | 'erase' | 'new'
export class Game {
  canvas = el('view') as HTMLCanvasElement
  renderer = new Renderer(this.canvas)
  device = new TimeDevice(this.renderer.env.texture)
  save = read()
  sound = new Sound(this.save)
  ui = new UI(this.save)
  level!: Level
  history = new PlayerHistory()
  film?: Film
  mode: Mode = 'menu'
  back: Mode = 'menu'
  unit = 5
  yaw = 0
  pitch = 0
  keys = new Set<string>()
  time = 0
  elapsed = 0
  accumulator = 0
  last = 0
  frames = 0
  seconds = 0
  fps = 60
  warning = 0
  notice = 0
  pending = 0
  travel = 0
  stepDelay = 0
  died = 0
  deathCause = ''
  running = true
  autosave = 0
  developer?: () => void
  controller = new AbortController()
  broadcasts: string[] = []
  subtime = 0
  speaker = ''
  rewindView = false
  lastOpen = false
  storageFail = false
  get shift() {
    return this.level.room.shift
  }
  get physics() {
    return this.level.room.physics
  }
  get camera() {
    return this.renderer.camera
  }
  get zone() {
    return { z: this.physics.feet.z, y: this.physics.feet.y }
  }
  constructor() {
    this.renderer.quality(this.save.quality)
    this.home()
    this.bind()
    requestAnimationFrame(this.frame)
  }
  store() {
    this.storageFail = !persist(this.save)
  }
  load(s: number, menu = false) {
    this.level?.room.dispose()
    this.history = new PlayerHistory()
    this.level = build(new Shift(s, this.save))
    this.renderer.lighting(this.level.room.scene, s)
    this.yaw = 0
    this.pitch = s === 8 ? -0.14 : [1, 4, 5, 9].includes(s) ? -0.228 : -0.115
    this.camera.fov = menu ? 54 : 75
    this.camera.updateProjectionMatrix()
    this.time =
      this.warning =
      this.notice =
      this.pending =
      this.stepDelay =
      this.travel =
      this.died =
      this.subtime =
      this.autosave =
        0
    this.lastOpen = this.rewindView = false
    this.keys.clear()
    this.accumulator = 0
    this.broadcasts = []
    this.unit = 5
    this.device.value = 0
    if (!menu) {
      this.save.stage = s
      if (s === 8) this.save.admin = true
      this.store()
      this.sound.room(s)
      this.play()
      this.say(intros[s], s === 10 ? '국장' : s === 8 ? '전신 스캐너' : '똑딱이')
      if (!s) this.sound.play('crt')
    } else this.menuCam()
    this.sync()
  }
  menuCam() {
    const cam = this.camera
    cam.position.set(-1.87 + Math.sin(this.elapsed * 0.15) * 0.085, 1.86, 2.46)
    cam.lookAt(-0.87, 1.61, -1.21)
  }
  home() {
    this.unlock('menu')
    this.sound.room(-1)
    this.load(0, true)
    this.menuCam()
    this.ui.home()
  }
  unlock(mode: Mode) {
    this.mode = mode
    this.keys.clear()
    if (document.pointerLockElement) document.exitPointerLock()
  }
  lock() {
    if (document.pointerLockElement === this.canvas) return
    try {
      this.canvas
        .requestPointerLock()
        ?.catch(() => this.notify('화면을 클릭하면 마우스 시점이 활성화됩니다.'))
    } catch {
      this.notify('마우스 잠금 대기 중')
    }
  }
  play() {
    this.mode = 'play'
    this.ui.hud()
    this.sync()
    this.lock()
    if (this.storageFail) this.notify('브라우저 저장소를 사용할 수 없습니다.')
  }
  pause() {
    if (this.mode !== 'play') return
    this.unlock('paused')
    this.ui.pause()
    this.store()
  }
  bind() {
    const opt = { signal: this.controller.signal }
    window.addEventListener('resize', () => this.renderer.resize(), opt)
    window.addEventListener('pagehide', () => this.store(), opt)
    document.addEventListener(
      'visibilitychange',
      () => {
        if (document.hidden) {
          this.pause()
          void this.sound.ctx?.suspend()
        } else if (this.sound.ctx) void this.sound.ctx.resume()
      },
      opt,
    )
    document.addEventListener(
      'pointerlockchange',
      () => {
        if (!document.pointerLockElement && this.mode === 'play') this.pause()
        if (document.pointerLockElement === this.canvas && this.mode !== 'play')
          document.exitPointerLock()
      },
      opt,
    )
    window.addEventListener('blur', () => this.pause(), opt)
    window.addEventListener(
      'keydown',
      (e) => {
        const key = e.code
        if (['Tab', 'Space', 'ArrowUp', 'ArrowDown'].includes(key) && this.mode === 'play')
          e.preventDefault()
        if (e.repeat) return
        if (this.mode !== 'play') {
          if (key === 'Escape' || (key === 'Tab' && this.mode === 'card')) {
            e.preventDefault()
            this.action('back')
          }
          if (key === 'Enter' && this.mode === 'pin') this.action('submit')
          return
        }
        this.keys.add(key)
        if (key === 'Escape') this.pause()
        if (key === 'Tab') {
          this.back = 'play'
          this.unlock('card')
          this.ui.card()
        }
        if (key === 'KeyR') this.load(this.shift.stage)
        if (key === 'Space') this.physics.jump()
        if (key === 'KeyE') this.interact()
        if (key === 'KeyQ') this.rewind()
      },
      opt,
    )
    window.addEventListener('keyup', (e) => this.keys.delete(e.code), opt)
    window.addEventListener('contextmenu', (e) => e.preventDefault(), opt)
    window.addEventListener(
      'mousemove',
      (e) => {
        if (
          this.mode === 'play' &&
          !this.history.active &&
          !this.died &&
          document.pointerLockElement === this.canvas
        ) {
          const factor = 0.0021 * this.save.sensitivity
          this.yaw -= e.movementX * factor
          this.pitch = T.MathUtils.clamp(this.pitch - e.movementY * factor, -1.54, 1.54)
          this.sync()
        }
      },
      opt,
    )
    this.canvas.addEventListener(
      'mousedown',
      (e) => {
        if (this.mode !== 'play') return
        if (!document.pointerLockElement) {
          this.lock()
          return
        }
        if (e.button === 0 || e.button === 2) this.shoot(e.button === 0 ? -1 : 1)
      },
      opt,
    )
    window.addEventListener(
      'wheel',
      (e) => {
        if (this.mode === 'play') this.unit = T.MathUtils.clamp(this.unit - Math.sign(e.deltaY), 1, 10)
      },
      { ...opt, passive: true },
    )
    this.ui.main.addEventListener(
      'click',
      (e) => {
        const key = (e.target as Element).closest('button')?.dataset.act
        if (key) {
          this.sound.resume()
          this.action(key)
        }
      },
      opt,
    )
    this.ui.main.addEventListener(
      'input',
      (e) => {
        const m = e.target as HTMLInputElement
        if (m.id === 'quality') {
          this.save.quality = m.value as Quality
          this.renderer.quality(this.save.quality)
        }
        if (m.id === 'mute') this.save.mute = m.checked
        if (m.id === 'volume' || m.id === 'sensitivity') this.save[m.id] = Number(m.value)
        this.sound.volume()
        this.store()
      },
      opt,
    )
  }
  action(key: string) {
    const panel = (txt: string, body: string) => this.ui.panel(txt, body)
    const ask = (txt: string, act: string) =>
      panel(
        '인사관리시스템',
        '<p>' +
          txt +
          '</p><button class="primary" data-act="' +
          act +
          '">진행</button><button data-act="back">돌아가기</button>',
      )
    switch (key) {
      case 'start':
        if (this.save.shifts && this.save.stage > 0) {
          this.mode = 'new'
          ask(
            '현재 층의 체크포인트를 바꾸고 지상에서 시작합니다. 문서와 결말 기록은 유지됩니다.',
            'begin',
          )
          break
        }
      case 'begin':
        this.save.shifts++
        this.load(0)
        break
      case 'resume':
        this.load(this.save.stage)
        break
      case 'reset':
        this.load(this.shift.stage)
        break
      case 'return':
        this.load(10)
        break
      case 'home':
        this.home()
        break
      case 'card':
      case 'settings':
        this.back = this.mode
        this.mode = key
        this.ui[key]()
        break
      case 'erase':
        this.mode = 'erase'
        ask('모든 진행 상황, 문서, 결말과 설정을 삭제합니다. 이 작업은 되돌릴 수 없습니다.', 'clear')
        break
      case 'clear':
        Object.assign(this.save, fresh())
        this.store()
        this.renderer.quality(this.save.quality)
        this.sound.volume()
        this.home()
        break
      case 'exit':
        this.mode = 'exit'
        panel(
          '접속 종료',
          '<h3>근무 시스템 종료</h3><p>이 탭을 닫아도 됩니다.</p><button data-act="home">메인 화면으로 복귀</button>',
        )
        break
      case 'submit':
        if (this.shift.password((el('code') as HTMLInputElement).value)) {
          this.sound.play('pass')
          this.play()
        } else {
          el('result').textContent =
            this.shift.t('tank') === 12
              ? '근무 완료 횟수가 일치하지 않습니다.'
              : '폐기물을 복원하고 12초를 먼저 반납하십시오.'
          this.sound.play('warning')
        }
        break
      case 'back':
        if (this.mode === 'menu' || this.mode === 'film') return
        if (this.mode === 'erase') {
          this.mode = 'settings'
          this.ui.settings()
          break
        }
        if (this.mode === 'pin' || this.mode === 'paused') this.play()
        else if (['card', 'settings'].includes(this.mode) && this.back !== 'menu') {
          if (this.back === 'play') this.play()
          else {
            this.mode = 'paused'
            this.ui.pause()
          }
        } else this.home()
    }
  }
  say(lines: string[], speaker = '똑딱이') {
    this.broadcasts = [...lines]
    this.speaker = speaker
    this.subtime = 0
  }
  notify(txt: string, bad = false) {
    this.ui.html('notice', txt)
    this.notice = 2.24
    if (bad) {
      this.sound.play('warning')
      this.warning = 0.37
    }
  }
  interact() {
    if (this.died || this.history.active || this.travel) return
    const hit = pick(this.level, this.camera),
      s = this.shift
    if (!hit) return this.notify('가까운 장치를 조준하십시오.', true)
    const id = hit.target.id
    if (s.stage === 7 && id === 'pin') {
      this.unlock('pin')
      this.ui.pin()
      return
    }
    if (s.targets[id]) return this.notify('좌클릭으로 회수하고 우클릭으로 주입합니다.')
    if (s.action(id)) {
      this.sound.play(id === 'stamp' ? 'stamp' : 'pass')
      if (id === 'tool') this.say(['오늘의 업무 목표 — 퇴근하십시오.'])
      if (id === 'auth') this.notify('생체 정보 일치율 100%　·　관리자 인증 완료')
      if (id === 'manage') this.notify('시험 개방 기록 발견　·　9초 전')
      if (id === 'button') this.notify('잠금 해제 완료　·　Q 자기 역행')
      if (s.ending && s.ending !== 'C') this.end(s.ending)
    } else
      this.notify(
        id === 'tool'
          ? '먼저 출근 도장을 찍으십시오.'
          : id === 'life'
            ? '관리자 인증이 필요합니다.'
            : '현재 사용할 수 없는 장치입니다.',
        true,
      )
  }
  shoot(dir: -1 | 1) {
    if (this.died || this.pending > 0 || this.travel || this.history.active || !this.shift.equipped)
      return
    const hit = pick(this.level, this.camera),
      s = this.shift
    if (!hit || !s.targets[hit.target.id]) return this.notify('시간을 조작할 수 없습니다.', true)
    const id = hit.target.id
    const delta = s.quote(id, dir, this.unit, this.zone)
    if (!delta || !s.transfer(id, delta, this.zone))
      return this.notify(
        s.targets[id].locked
          ? '관리자 잠금 상태입니다.'
          : dir === 1 && !s.battery
            ? '회수한 시간이 없습니다.'
            : '범위 또는 전송 조건을 확인하십시오.',
        true,
      )
    const actor = this.level.actors[id]
    actor.start()
    this.pending = actor.duration
    this.level.stream.fire(hit.point, dir > 0)
    this.device.forward = dir > 0
    this.device.pulse = 1
    this.sound.play(dir > 0 ? 'forward' : 'back')
    if (id === 'glass' || id === 'bridge') this.sound.play('glass')
    if (['crate', 'belt', 'A', 'B', 'C'].includes(id)) this.sound.play('motor')
    if (id === 'bomb') {
      this.sound.play('warning')
      if (s.dead) this.die('폭발')
    }
    if (s.stage === 7 && records[id] && !s.t(id)) {
      this.say(
        [
          records[id][1],
          ...(id === 'bill'
            ? [
                records.maintenance[1],
                '해당 기록은 신입 직원이 열람할 수 없습니다.',
                '신입 직원이 맞으시죠?',
              ]
            : []),
        ],
        '복원 기록',
      )
      this.store()
    }
    if (id === 'glass' && !s.t(id))
      this.say(['오늘 사용한 시간이 누구의 것이었는지 생각해 보셨습니까?'], '유리벽 각인')
    if (s.solved && s.stage === 1)
      this.say([
        '축하합니다. 첫 번째 업무를 완료하셨습니다.',
        '추가로 발생한 천장 파손은 다음 직원이 처리할 예정입니다.',
      ])
  }
  rewind() {
    if (this.died || this.travel || this.history.active) return
    if (this.history.count < 300 || !this.shift.rewind())
      return this.notify(
        this.shift.stage < 8
          ? '8층에서 해금됩니다.'
          : !this.shift.personal
            ? '자기 시간 소진　·　R 초기화'
            : '최근 5초의 기록과 배터리 여유가 필요합니다.',
        true,
      )
    this.history.begin()
    this.sound.play('back')
    this.device.pulse = 1
    this.device.forward = false
  }
  die(cause: string) {
    if (this.died) return
    this.deathCause = cause
    this.died = 0.01
    this.save.deaths++
    this.shift.dead = true
    this.sound.play('blast')
    this.store()
    const { scene, k } = this.level.room
    for (let i = 0; i < 46; i++) {
      const m = k.box(scene, 0, 0, 0, 0.086, 0.086, 0.15, i % 3 ? 0x463e35 : k.basic(0xff983b))
      const origin = this.camera.position
        .clone()
        .add(new T.Vector3(0, -0.38, -1.48).applyQuaternion(this.camera.quaternion))
      this.level.room.anim.push(() => {
        const u = Math.min(0.52, this.died, Math.max(0, 2.85 - this.died))
        m.position
          .copy(origin)
          .addScaledVector(
            new T.Vector3(Math.sin(i * 5) * 4, 4 + 3 * Math.cos(i * 2.4) - 9 * u, Math.cos(i) * 2),
            u,
          )
        m.rotation.set(i * u, 2 * u, 3 * u)
      })
    }
  }
  end(e: Ending) {
    this.unlock('film')
    this.ui.set('<h3 id="filmTitle"></h3><div id="sub"></div>', 'film')
    this.film = new Film(e, this.level, this.camera, this.sound)
  }
  next() {
    let s = this.shift.stage
    if (s === 10) {
      if (this.shift.ending) this.end(this.shift.ending)
      return
    }
    if (s === 9) {
      discover(this.save.docs, 'research')
      this.say(research, '연구 영상　000000')
      this.travel = 15.6
      return
    }
    discover(this.save.completed, s)
    this.load(s + 1)
  }
  sync() {
    this.camera.position.copy(this.physics.feet)
    this.camera.position.y += 1.65
    this.camera.rotation.set(this.pitch, this.yaw, 0, 'YXZ')
  }
  tick() {
    const { room, actors } = this.level,
      p = this.physics,
      s = this.shift,
      dt = STEP
    this.time += dt
    if (this.mode !== 'play') {
      if (this.mode === 'menu') for (let animate of room.anim) animate(this.time, dt)
      return
    }
    this.save.seconds += dt
    if ((this.autosave += dt) > 10) {
      this.autosave = 0
      this.store()
    }
    if (this.broadcasts.length) {
      if (!this.subtime) this.sound.play('bell')
      this.subtime += dt
      const line = this.broadcasts[0]
      this.ui.html('sub', '<b>' + this.speaker + '　</b>' + line.slice(0, Math.ceil(25 * this.subtime)))
      if (this.subtime > Math.max(2.6, line.length * 0.079 + 1.03)) {
        this.broadcasts.shift()
        this.subtime = 0
        this.ui.html('sub', '')
      }
    } else if (s.stage === 10 && !s.stamped) {
      s.stamped = true
      this.sound.play('door')
    }
    if (this.travel) {
      for (let animate of room.anim) animate(this.time, dt)
      this.travel -= dt
      if (this.travel <= 0) {
        discover(this.save.completed, 9)
        this.load(10)
      }
      return
    }
    if ((this.notice -= dt) < 0) this.ui.html('notice', '')
    this.warning -= dt
    for (let animate of room.anim) animate(this.time, dt)
    if (this.died) {
      this.died += dt
      if (this.died > 0.32)
        this.ui.html(
          'target',
          '<b>사망 확인서　 /　' +
            this.deathCause +
            '</b><br>근무 상태　정상　·　퇴근 인정　불가<br>사망은 유효한 퇴근 사유가 아닙니다.',
        )
      if (this.died > 1.95) {
        this.ui.html('notice', '비상 복구 재원 — 사원번호 000001')
        for (let a of Object.values(actors))
          a.transformAtTime(
            T.MathUtils.lerp(a.data.currentTime, a.data.initialTime, Math.min(1, this.died - 1.95)),
          )
      }
      if (this.died > 3.05) this.load(s.stage)
      return
    }
    for (let a of Object.values(actors)) a.update(dt)
    if (this.pending > 0 && (this.pending -= dt) <= 0.00001) {
      this.pending = 0
      s.finish()
    }
    if (s.solved !== this.lastOpen) {
      this.lastOpen = s.solved
      this.sound.play('door')
    }
    const key = (k: string) => +this.keys.has(k)
    const wish = new T.Vector3(key('KeyD') - key('KeyA'), 0, key('KeyS') - key('KeyW'))
      .normalize()
      .multiplyScalar(key('ShiftLeft') || key('ShiftRight') ? 6.5 : 4.5)
      .applyAxisAngle(new T.Vector3(0, 1, 0), this.yaw)
    const prev = p.ground,
      frame = this.history.next()
    this.rewindView = !!frame
    if (frame) {
      this.yaw = frame.yaw
      this.pitch = frame.pitch
    }
    p.step(wish, frame?.p)
    if (!frame && s.stage >= 8 && s.stage <= 9 && s.personal)
      this.history.record(p.feet, this.yaw, this.pitch)
    if (prev && !p.ground && p.velocity.y > 1) this.sound.play('jump')
    if (!prev && p.ground && this.time > 0.2) this.sound.play('land')
    if (p.ground && wish.length() > 0.5 && (this.stepDelay -= dt) <= 0) {
      this.sound.play(p.ride && p.ride.box.w < 4 ? 'metal' : 'step')
      this.stepDelay = 2.1 / wish.length()
    }
    const pos = p.feet
    if (s.stage === 6 && pos.z < -4.49 && s.midway) s.crossed = true
    if (pos.y < -6) {
      this.die('추락')
      return
    }
    if (
      !s.checkpoint &&
      (pos.z < room.end + 2 || (s.stage === 6 && Math.abs(pos.z + 4) < 1)) &&
      this.notice < 0
    )
      this.notify('관리국 자산의 무단 반출은 금지되어 있습니다.', true)
    this.sync()
    if (
      pos.z < room.end - 0.51 &&
      Math.abs(pos.x) < 1.87 &&
      pos.y >= room.high - 0.25 &&
      s.solved &&
      !this.pending
    ) {
      this.sound.play('pass')
      this.next()
    }
  }
  hud() {
    const { actors, room } = this.level,
      s = this.shift
    const hit = pick(this.level, this.camera),
      id = hit?.target.id ?? '',
      o = s.targets[id]
    let text = ''
    for (let a of Object.values(actors)) a.preview.visible = false
    if (o) {
      const minus = -s.quote(id, -1, this.unit, this.zone),
        plus = s.quote(id, 1, this.unit, this.zone)
      const delta = minus ? -minus : plus
      actors[id].show(delta, this.time)
      text =
        '<b>' + o.name + '</b>　' + o.currentTime + '초　 /　' + o.minTime + '–' + o.maxTime + '초<br>'
      text += o.locked
        ? '시간축 잠금'
        : this.pending
          ? '전송 중…'
          : '<span class="cyan">회수 ' +
            minus +
            '초</span>　<span class="orange">주입 ' +
            plus +
            '초</span>' +
            (delta ? '<br>예상　' + o.currentTime + ' → ' + (o.currentTime + delta) + '초' : '')
    } else if (hit) text = '<b>E</b>　' + hit.target.label
    if (this.rewindView) text = '개인 시간 역행 중'
    if (this.travel) text = '승강기 하강 중　·　B10'
    if (!this.died) this.ui.update(s, this.unit, this.history.count, text, this.warning > 0)
    el('flash').style.background = this.died
      ? 'rgba(144,30,10,' + Math.max(0.31, 1 - this.died * 2) + ')'
      : this.rewindView
        ? 'radial-gradient(transparent 25%,#27d5bf99)'
        : this.warning > 0
          ? 'radial-gradient(transparent 65%,#ba302e66)'
          : ''
    if (this.travel) {
      this.camera.position.set(0, room.high + 1.66 + Math.sin(this.travel * 3) * 0.025, room.end - 0.88)
      this.camera.lookAt(0, room.high + 1.66, room.end - 4)
      this.camera.fov = 59
      this.camera.updateProjectionMatrix()
    }
  }
  frame = (stamp: number) => {
    if (!this.running) return
    requestAnimationFrame(this.frame)
    const dt = Math.min(0.1, (stamp - this.last) / 1000)
    this.last = stamp
    if (document.hidden) return
    this.frames++
    this.seconds += dt
    this.elapsed += dt
    if (this.seconds >= 1) {
      this.fps = this.frames / this.seconds
      this.frames = 0
      this.seconds = 0
      if (this.mode === 'play' || this.mode === 'menu') this.renderer.adjust(this.fps)
    }
    if (this.film) {
      const movie = this.film
      this.renderer.render(movie.tick(dt))
      if (movie.t >= movie.duration) {
        discover(this.save.endings, movie.e)
        discover(this.save.completed, 10)
        this.store()
        movie.dispose()
        this.film = undefined
        this.mode = 'end'
        this.ui.ending(movie.e)
      }
      return
    }
    if (this.mode !== 'menu' && this.mode !== 'play') {
      this.developer?.()
      return
    }
    this.accumulator += dt
    while (this.accumulator >= STEP) {
      this.accumulator -= STEP
      this.tick()
      if (this.film) return
    }
    const { room, stream } = this.level
    if (this.mode === 'menu') this.menuCam()
    else this.hud()
    stream.update(dt, this.camera)
    const device = this.mode === 'play' && this.shift.equipped && !this.travel
    if (device)
      this.device.animate(
        dt,
        this.time,
        Math.hypot(this.physics.velocity.x, this.physics.velocity.z),
        this.shift.battery,
        this.unit,
        this.camera.aspect,
      )
    this.developer?.()
    this.renderer.render(room.scene, device ? this.device.scene : undefined)
  }
  dispose() {
    this.running = false
    this.controller.abort()
    this.film?.dispose()
    this.level.room.dispose()
    this.device.k.dispose()
    this.renderer.dispose()
    void this.sound.ctx?.close()
  }
}
