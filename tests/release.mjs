import { preview } from 'vite'
import assert from 'node:assert/strict'
import { run } from './browser.mjs'

const server = await preview({ preview: { host: '127.0.0.1', port: 4173, strictPort: true } })
try {
  process.env.GAME_URL = 'http://127.0.0.1:4173/'
  await run(async (page, shot) => {
    await shot('release')
    assert.equal(await page.evaluate(() => 'dot' in window || !!document.querySelector('#debug')), false)
    await page.click('[data-act=start]')
    await page.waitForFunction(() => !!document.pointerLockElement)
    await page.keyboard.down('w')
    await page.waitForTimeout(800)
    await page.keyboard.up('w')
    await page.keyboard.press('Tab')
    await page.waitForSelector('.badge')
    assert.match(await page.locator('.badge').innerText(), /000001/)
    console.log('Production game and employee card OK')
  })
} finally {
  server.httpServer.close()
}
