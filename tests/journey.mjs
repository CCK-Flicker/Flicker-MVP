import { run } from './browser.mjs'
await run(async (p, shot) => {
  p.on('console', (m) => {
    if (m.type() === 'log') console.log(m.text())
  })
  await p.click('[data-act=start]')
  await p.waitForFunction(() => window.dot?.mode === 'play' && document.pointerLockElement)
  await p.evaluate(() => {
    const g = window.dot
    // Drive the real fixed steps synchronously. No teleporting, collision overrides or puzzle writes.
    g.running = false
    const pos = () => g.physics.feet
    const status = () =>
      JSON.stringify({
        stage: g.shift.stage,
        feet: pos(),
        mode: g.mode,
        aim: window.hit(),
        battery: g.shift.battery,
        dead: g.died,
        values: Object.fromEntries(
          Object.entries(g.shift.targets).map(([id, o]) => [id, o.currentTime]),
        ),
      })
    const check = (ok, msg) => {
      if (!ok) throw new Error(msg + ' ' + status())
    }
    const tick = (n) => {
      for (let j = 0; j < n; j++) {
        g.tick()
        check(!g.died, 'died')
      }
    }
    const point = (x, y, z) => {
      const dx = x - pos().x,
        dy = y - pos().y - 1.65,
        dz = z - pos().z
      g.yaw = Math.atan2(-dx, -dz)
      g.pitch = Math.atan2(dy, Math.hypot(dx, dz))
      g.sync()
    }
    const aim = (name, x, y, z) => {
      point(x, y, z)
      check(window.hit() === name, 'target missed ' + name)
    }
    const walk = (x, z, jump = false) => {
      if (jump) g.physics.jump()
      const stage = g.shift.stage
      g.keys.add('KeyW')
      let i = 0
      while (
        Math.hypot(x - pos().x, z - pos().z) > 0.19 &&
        i++ < 550 &&
        stage === g.shift.stage &&
        !g.travel &&
        !g.film
      ) {
        g.yaw = Math.atan2(pos().x - x, pos().z - z)
        g.pitch = -0.2
        tick(1)
      }
      g.keys.clear()
      if (g.film || g.travel || g.shift.stage !== stage) return
      tick(11)
      check(i < 550, 'cannot walk to ' + x + ',' + z)
    }
    const use = (id, x, y, z) => {
      aim(id, x, y, z)
      g.interact()
      if (!g.film && g.mode === 'play') tick(5)
    }
    const shot = (id, n, x, y, z) => {
      aim(id, x, y, z)
      const t = g.shift.t(id)
      g.unit = Math.abs(n)
      g.shoot(Math.sign(n))
      check(g.shift.t(id) === t + n, 'rejected shot ' + id + ' ' + n)
      tick(152)
    }
    const leave = () => {
      const s = g.shift.stage
      check(g.shift.solved, 'unsolved')
      tick(85)
      walk(0, g.level.room.end - 1.12)
      if (g.travel) tick(975)
      check(g.shift.stage === s + 1 || (s === 10 && g.film), 'exit not reached')
      console.log('passed ' + s + ' → ' + g.shift.stage)
    }
    const lift = (z, n) => {
      walk(0, z + 2.58)
      walk(0, z, true)
      check(pos().y > 0.75, 'crate jump')
      shot('crate', -n, 0, 0.78, z - 0.48)
      check(Math.abs(pos().y - 4) < 0.06, 'lost ride')
    }
    const drop = (z) => {
      walk(0.82, z + 1.1)
      tick(310)
      walk(4.25, z + 1.16)
      tick(35)
      check(pos().y < 0.1, 'did not land')
      use('button', 4.39, 1.13, z)
      check(g.shift.pressed, 'no button')
      g.rewind()
      tick(90)
      check(pos().y > 3.96 && g.shift.pressed && g.shift.battery === 5, 'history failed')
    }
    const desk = () => {
      walk(0, 2)
      walk(2.93, 1.56)
      walk(2.95, -4.8)
      walk(0, -6)
    }
    const enter = () => {
      tick(1250)
      desk()
    }
    const routes = [
      () => {
        tick(90)
        walk(0.96, 1.59)
        use('stamp', 1.65, 1.46, -0.88)
        use('tool', 1.46, 1.125, -0.15)
        tick(164)
        desk()
        leave()
      },
      () => {
        shot('bridge', -5, 0, 0.052, -1.94)
        shot('plant', 5, 3.1, 0.41, -0.44)
        leave()
      },
      () => {
        lift(-5, 6)
        shot('clock', 6, 2.61, 5.83, -11)
        leave()
      },
      () => {
        shot('glass', -8, -3.44, 0.32, 3)
        shot('ice', 5, 0, 1.46, -0.31)
        walk(0, -3.4)
        shot('belt', 3, 0, 0, -3.95)
        check(pos().z < -13, 'belt detached')
        leave()
      },
      () => {
        point(2.53, 1.51, -0.45)
        check(window.hit() !== 'A', 'through-wall target')
        shot('bridge', -3, 0, 0.052, -1.94)
        walk(0, 0.07)
        shot('A', 3, 2.53, 1.51, -0.45)
        walk(0, -6.54)
        shot('bridge', -2, 0, 0, -7.33)
        shot('B', 2, -2.53, 1.51, -7)
        walk(0, -12.5)
        shot('bridge', -3, 0, 0, -13.33)
        shot('C', 3, 2.53, 1.51, -13)
        leave()
      },
      () => {
        shot('bridge', -7, 0, 0.052, -1.94)
        shot('plant', 3, 3.1, 0.41, -0.44)
        shot('ice', 2, -3.14, 1.55, -0.31)
        shot('bomb', 2, -3.83, 1.5, 3.83)
        leave()
      },
      () => {
        shot('A', -5, 0, 2.51, -1)
        walk(0, 1.57)
        walk(0, -1.69, true)
        shot('B', 5, 0, 0.32, -3.09)
        walk(0, -4.96, true)
        check(g.shift.crossed, 'did not cross')
        shot('B', -1, 0, 1.92, -5.26)
        shot('C', 1, 0, 1.8, -6.75)
        walk(0, -7.51, true)
        walk(0, -10.72, true)
        leave()
      },
      () => {
        shot('list', -4, -3.1, 0.32, 0.61)
        shot('cctv', -5, 3.1, 0.32, 0.61)
        walk(0, -3.8)
        shot('tank', 9, 2.67, 1.51, -7)
        shot('bill', -3, -3.1, 0.32, -7)
        shot('tank', 3, 2.67, 1.51, -7)
        walk(-1.25, -12.94)
        use('pin', -2.28, 1.15, -14.91)
        check(g.mode === 'pin', 'pin interaction')
      },
      () => {
        drop(-8)
        shot('receiver', 5, -2.51, 5.5, -11)
        leave()
      },
      () => {
        shot('bridge', -6, 0, 0.05, -0.94)
        shot('safe', 4, 2.86, 1.51, 0.63)
        lift(-13, 3)
        walk(0, -16.5)
        shot('lift', 5, -1.56, 5.51, -20.91)
        drop(-18)
        shot('lift', 5, -1.56, 5.51, -20.91)
        leave()
      },
      () => {
        enter()
        walk(2.39, -7.36)
        use('auth', 3.82, 1.15, -9.4)
        walk(2.29, -11.57)
        use('manage', 2.42, 1.15, -13.7)
        shot('gate', -9, 0, 1.78, -15)
        walk(1.35, -9.4)
        walk(-1.55, -5.01)
        shot('plant', 9, -1.18, 1.12, -0.48)
        walk(-1.38, -9.8)
        walk(0, -11.84)
        leave()
        check(g.film.e === 'C', 'ending C')
      },
    ]

    window.test = { routes, check, enter, use, walk, tick, status, leave }
  })
  for (let i = 0; i <= 10; i++) {
    await p.evaluate((i) => window.test.routes[i](), i)
    if (i === 7) {
      await p.fill('#code', '1847')
      await p.click('[data-act=submit]')
      await p.waitForFunction(() => document.pointerLockElement)
      await p.evaluate(() => {
        window.test.walk(0, -13)
        window.test.leave()
      })
    }
  }
  for (const e of ['C', 'A', 'B']) {
    if (e !== 'C') {
      await p.click('[data-act=return]')
      await p.evaluate((e) => {
        const { enter, use, walk, check } = window.test
        enter()
        if (e === 'A') use('settle', 0, 1.15, -8)
        else {
          walk(2.4, -7.44)
          use('auth', 3.82, 1.15, -9.4)
          walk(-2.33, -7.22)
          use('life', -3.93, 1.15, -9.4)
          walk(-2, -11.6)
          use('route', -2.42, 1.15, -13.7)
        }
        check(window.dot.film?.e === e, 'ending ' + e)
      }, e)
    }
    await p.evaluate(() => {
      const g = window.dot
      const movie = g.film
      for (let i = 0; i < 75; i++) g.renderer.render(movie.tick(0.1))
    })
    await shot('ending' + e)
    await p.evaluate((e) => {
      const g = window.dot
      for (let i = 0; i < 115 && g.film; i++) {
        g.running = true
        g.frame(g.last + 100)
        g.running = false
      }
      window.test.check(g.save.endings.includes(e), 'ending not stored')
    }, e)
    console.log('ending ' + e + ' saved')
  }
  await p.reload()
  await p.waitForFunction(() => window.dot?.save.endings.length === 3)
  await p.click('[data-act=resume]')
  await p.waitForFunction(() => window.dot?.shift.stage === 10)
  console.log('save and continue OK')
})
