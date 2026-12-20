import { chromium } from 'playwright-core'
import { mkdir } from 'node:fs/promises'
import assert from 'node:assert/strict'
export async function run(task) {
  await mkdir('.artifacts', { recursive: true })
  const browser = await chromium.launch({
    channel: process.env.BROWSER || 'chrome',
    headless: true,
    args: ['--enable-unsafe-swiftshader', '--disable-background-timer-throttling'],
  })
  try {
    const p = await browser.newPage({ viewport: { width: 1280, height: 720 } })
    const errors = []
    p.on('response', (r) => {
      if (r.status() >= 400) console.log(r.status(), r.url())
    })
    p.on('pageerror', (err) => {
      console.log(err)
      errors.push(err.message)
    })
    p.on('console', (m) => {
      if (m.type() === 'error' || m.type() === 'warning') console.log(m.text().slice(0, 700))
      if (m.type() === 'error') errors.push(m.text())
    })
    await p.goto(process.env.GAME_URL || 'http://127.0.0.1:5173/')
    await p.waitForSelector('.menu', { timeout: 35000 })
    const shot = async (name) => p.screenshot({ path: '.artifacts/' + name + '.png', timeout: 30000 })
    await task(p, shot)
    assert.deepEqual(errors, [])
  } finally {
    await browser.close()
  }
}
