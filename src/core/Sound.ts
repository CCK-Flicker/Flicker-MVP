import type { Save } from './SaveManager'
export class Sound {
  ctx?: AudioContext
  master?: GainNode
  hum?: GainNode
  noise?: AudioBuffer
  constructor(public save: Save) {}
  resume() {
    if (!this.ctx) {
      const c = (this.ctx = new AudioContext())
      this.master = c.createGain()
      this.master.connect(c.destination)
      this.hum = c.createGain()
      this.hum.connect(this.master)
      for (let f of [48, 60, 119, 241]) {
        const o = c.createOscillator()
        o.frequency.value = f
        o.connect(this.hum)
        o.start()
      }
      this.noise = c.createBuffer(1, c.sampleRate * 2, c.sampleRate)
      let x = this.noise.getChannelData(0)
      for (let i = 0; i < x.length; i++) x[i] = Math.random() * 2 - 1
    }
    void this.ctx.resume()
    this.volume()
  }
  volume() {
    if (this.master) this.master.gain.value = this.save.mute ? 0 : this.save.volume
  }
  room(s: number) {
    if (this.hum) this.hum.gain.value = s < 0 ? 0 : s === 0 ? 0.009 : 0.016
  }
  tone(
    a: number,
    b: number,
    len = 0.2,
    volume = 0.14,
    wait = 0,
    type: OscillatorType | 'noise' = 'sine',
  ) {
    const c = this.ctx
    if (!c) return
    const g = c.createGain(),
      t = c.currentTime + wait
    let source: AudioScheduledSourceNode
    if (type === 'noise') {
      const n = c.createBufferSource(),
        filter = c.createBiquadFilter()
      n.buffer = this.noise!
      n.loop = true
      filter.type = 'bandpass'
      filter.frequency.setValueAtTime(a, t)
      filter.frequency.exponentialRampToValueAtTime(b, t + len)
      n.connect(filter)
      filter.connect(g)
      source = n
    } else {
      const o = c.createOscillator()
      o.type = type
      o.frequency.setValueAtTime(a, t)
      o.frequency.exponentialRampToValueAtTime(b, t + len)
      o.connect(g)
      source = o
    }
    g.gain.setValueAtTime(0.001, t)
    g.gain.exponentialRampToValueAtTime(volume, t + 0.012)
    g.gain.exponentialRampToValueAtTime(0.0001, t + len)
    g.connect(this.master!)
    source.start(t)
    source.stop(t + len + 0.02)
  }
  play(id: string) {
    const tone = this.tone.bind(this),
      noise = (a: number, b: number, d: number, v = 0.26) => tone(a, b, d, v, 0, 'noise')
    switch (id) {
      case 'bell':
        tone(659, 659, 0.42, 0.077)
        tone(988, 988, 0.62, 0.065, 0.15)
        break
      case 'step':
        noise(330, 85, 0.22)
        break
      case 'metal':
        tone(349, 164, 0.135, 0.061)
        noise(1500, 270, 0.19)
        break
      case 'jump':
        noise(320, 1430, 0.24)
        break
      case 'land':
        tone(111, 42, 0.18)
        noise(370, 120, 0.25)
        break
      case 'warning':
        tone(154, 102, 0.22, 0.1, 0, 'square')
        break
      case 'door':
        noise(160, 980, 1.3, 0.55)
        tone(62, 138, 1, 0.18)
        tone(129, 45, 0.27, 0.17, 0.88)
        break
      case 'stamp':
        noise(960, 86, 0.11, 0.65)
        tone(136, 52, 0.18, 0.35)
        tone(500, 340, 0.098, 0.11, 0.1)
        break
      case 'pass':
        tone(660, 660, 0.22)
        tone(884, 884, 0.4, 0.09, 0.095)
        break
      case 'forward':
      case 'back': {
        let f = id === 'forward'
        tone(f ? 244 : 1100, f ? 1260 : 126, 0.56, 0.16, 0, 'triangle')
        noise(f ? 240 : 3100, f ? 2600 : 260, 0.63)
        tone(1480, 1650, 0.23, 0.06, 0.41)
        break
      }
      case 'glass':
        for (let i = 0; i < 6; i++) tone(900 + i * 170, 2700, 0.33, 0.055, i * 0.048)
        break
      case 'motor':
        noise(426, 178, 1.58)
        tone(72, 122, 1.43, 0.16, 0, 'triangle')
        break
      case 'blast':
        tone(126, 24, 1.26, 0.6)
        noise(940, 54, 1.74, 1)
        break
      case 'bird':
        tone(2050, 3410, 0.16, 0.06)
        tone(3050, 2030, 0.22, 0.05, 0.145)
        noise(405, 730, 3, 0.07)
        break
      case 'crt':
        noise(6300, 910, 0.37, 0.14)
        break
    }
  }
}
