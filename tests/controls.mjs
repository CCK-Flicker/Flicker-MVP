import { run } from './browser.mjs'
import assert from 'node:assert/strict'
await run(async (p, shot) => {
  await p.setViewportSize({ width: 1920, height: 1080 })
  await p.click('[data-act=settings]')
  await p.selectOption('#quality', '보통')
  await p.check('#mute')
  await p.click('[data-act=back]')
  await p.click('[data-act=start]')
  await p.waitForFunction(() => !!document.pointerLockElement)
  await p.keyboard.press('Tab')
  await p.waitForSelector('.badge')
  await p.click('[data-act=back]')
  await p.waitForFunction(() => !!document.pointerLockElement)
  await p.keyboard.press('Escape')
  await p.waitForSelector('[data-act=reset]')
  await p.click('[data-act=back]')
  await p.waitForFunction(() => !!document.pointerLockElement)
  await p.evaluate(() => window.dot.load(1))
  await p.waitForTimeout(700)
  const stats = await p.evaluate(async () => {
    const g = window.dot,
      canvas = g.canvas,
      gl = g.renderer.gl.getContext()
    const start = performance.now(),
      before = canvas.width
    let frames = 0
    while (performance.now() - start < 4000) {
      await new Promise((resolve) => requestAnimationFrame(resolve))
      frames++
    }
    return {
      fps: Math.round((frames / (performance.now() - start)) * 1000),
      width: before,
      finalWidth: canvas.width,
      finalHeight: canvas.height,
      muted: g.save.mute,
      mode: g.mode,
      aim: window.hit(),
      renderer: gl.getParameter(gl.RENDERER),
    }
  })
  console.log('B01', stats)
  assert.equal(stats.muted, true)
  assert.equal(stats.aim, 'bridge')
  await shot('bridge')
  await p.mouse.down()
  await p.mouse.up()
  await p.waitForFunction(() => window.dot.shift.battery === 5, {}, { timeout: 3500 })
  await p.keyboard.press('r')
  await p.waitForFunction(() => window.dot.shift.battery === 0)
  await p.evaluate(() => {
    const g = window.dot
    g.load(5)
    for (let i = 0; i < 15; i++) g.tick()
    g.unit = 7
    g.shoot(-1)
    for (let i = 0; i < 120; i++) g.tick()
    const pos = g.physics.feet
    g.yaw = Math.atan2(3.83 + pos.x, pos.z - 3.83)
    g.pitch = -0.045
    g.sync()
    if (window.hit() !== 'bomb') throw Error('bomb aim failed')
    g.unit = 3
    g.shoot(1)
    if (!g.died) throw Error('no explosion')
  })
  await p.waitForFunction(() => document.querySelector('#target')?.textContent.includes('사망 확인서'))
  await shot('death')
  await p.waitForFunction(() => window.dot.died === 0 && window.dot.save.deaths === 1)
  assert.deepEqual(
    await p.evaluate(() => [
      window.dot.shift.t('bridge'),
      window.dot.shift.battery,
      window.dot.shift.t('bomb'),
    ]),
    [7, 0, 0],
  )
  console.log('options, pause, real click, reset and death recovery OK')
})
