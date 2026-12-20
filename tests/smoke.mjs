import { run } from './browser.mjs'
await run(async (p, shot) => {
  await shot('menu')
  await p.click('[data-act=start]')
  await p.waitForSelector('#mission')
  await p.keyboard.down('w')
  await p.waitForTimeout(940)
  await p.keyboard.up('w')
  console.log(
    await p.evaluate(() => [
      document.pointerLockElement?.id,
      window.dot?.physics.feet,
      window.dot?.fps,
      window.dot?.renderer.gl.info.render,
    ]),
  )
  await shot('walk')
  if (!(await p.evaluate(() => !!window.dot))) return
  for (let i of [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]) {
    await p.evaluate((i) => window.dot.load(i), i)
    await p.waitForTimeout(240)
    await shot('room' + i)
    console.log(
      i,
      await p.evaluate(() => [
        window.dot.mode,
        window.dot.physics.feet,
        window.dot.renderer.gl.info.memory,
      ]),
    )
  }
})
