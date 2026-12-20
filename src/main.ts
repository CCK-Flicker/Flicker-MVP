import './ui/style.css'
import RAPIER from '@dimforge/rapier3d-compat'
import { Game } from './core/Game'
import { el } from './ui/UI'
async function start() {
  await Promise.all([
    RAPIER.init(),
    document.fonts.load('800 48px "Noto Sans KR Variable"', '시간 관리국'),
  ])
  const game = new Game()
  if (import.meta.env.DEV) {
    const { debug } = await import('./core/Debug')
    debug(game)
    import.meta.hot?.dispose(() => game.dispose())
  }
}
start().catch((error) => {
  console.error(error)
  el('ui').textContent = '시설 연결 실패　·　WebGL 2 사용 설정을 확인하십시오.'
})
