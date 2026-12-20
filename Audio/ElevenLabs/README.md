# 시간 관리국 · ElevenLabs 음성

확정한 안내 방송 목소리는 **Hani**입니다. 모델은 eleven_v4, 보이스 ID는 Ldr6pbPAWs2LIP4OPHYn입니다.

## 첫 번째 방 중심 수정본

[튜토리얼, 바깥 풍경, 퇴실 안내](tutorial-montage/)에 Hani 음성 원본 두 테이크와 편집 음성, 시각별 자막을 넣었습니다. 시연은 게임 커밋 8fc6f85에서 녹화했습니다.

## 이전 3분 편집본

[아틀라스와 첫 번째 방의 조명과 조작 안내를 개선한 버전](https://github.com/CCK-Flicker/Flicker-MVP/commit/35257d2ac3e1a9fe7bdde7bc7c330fbd0c35c0fe)의 시연입니다. 표의 시작 위치는 30fps 기준 분, 초, 프레임 순서입니다.

| 영상 시작 위치 | 편집용 파일 | 내용 |
| --- | --- | --- |
| 00:03:01 | [국가 시간관리국 방송](broadcast/mix.wav) | 검열음과 테이프 효과 포함. 시간 보존 법칙의 숫자 예시는 뺐습니다. |
| 00:47:07 | [시연 및 퇴실 안내](submission/narration.wav) | 게임 소리와 잡음을 뺀 음성 트랙. [시각별 대본](submission/script.md) |

도입부에서 효과를 직접 넣으려면 방송 믹스 대신 [편집 음성](broadcast/voice.wav)을 믹스 시작 후 0.72초에 배치합니다. Flicker 음악은 별도입니다.

## 녹음 구분

- [아틀라스](atlas/)와 [집하장 및 첫 번째 방](submission/)은 각각 첫 번째 테이크를 편집했습니다. [프롤로그 녹음 대본](atlas/script.txt) · [추가 녹음 대본](submission/yard-stage1.txt)
- [10개 층 본편](department/)은 별개의 시연입니다. [본편 대본](department/script.txt)
- [이전 버전](archive/)과 [안내 방송 톤 테스트](tests/)는 비교용입니다.

## 파일 목록

| 파일 | 초 | 내용 |
| --- | ---: | --- |
| [submission/narration.wav](submission/narration.wav) | 132.77 | 최종 시연과 퇴실 안내 |
| [submission/yard-stage1-01.mp3](submission/yard-stage1-01.mp3) | 37.36 | 집하장 및 첫 번째 방 A · 채택 |
| [submission/yard-stage1-02.mp3](submission/yard-stage1-02.mp3) | 37.60 | 집하장 및 첫 번째 방 B |
| [broadcast/voice.wav](broadcast/voice.wav) | 43.04 | 제출본 방송 편집 음성 · 숫자 예시 삭제 |
| [broadcast/mix.wav](broadcast/mix.wav) | 44.20 | 제출본 붉은 방송 · 검열음과 테이프 효과 포함 |
| [broadcast/conservation-01.mp3](broadcast/conservation-01.mp3) | 5.68 | 보존 법칙 수정 녹음 A · 채택 |
| [broadcast/conservation-02.mp3](broadcast/conservation-02.mp3) | 5.68 | 보존 법칙 수정 녹음 B |
| [tests/01-announcement.mp3](tests/01-announcement.mp3) | 6.19 | 안내 방송 초안 |
| [tests/02-dry.mp3](tests/02-dry.mp3) | 6.24 | 건조한 톤 |
| [tests/03-announcement-final.mp3](tests/03-announcement-final.mp3) | 7.24 | 안내 방송 확정 샘플 |
| [tests/04-first-day.mp3](tests/04-first-day.mp3) | 6.24 | 첫 출근 안내 |
| [archive/world-v1.wav](archive/world-v1.wav) | 19.29 | 초기 세계관 안내 |
| [archive/gameplay-source.mp3](archive/gameplay-source.mp3) | 24.72 | 초기 시연 원본 |
| [archive/gameplay.wav](archive/gameplay.wav) | 24.72 | 초기 시연 편집본 |
| [broadcast/source.mp3](broadcast/source.mp3) | 43.04 | 국가 시간관리국 안내 원본 |
| [broadcast/edit-v1.wav](broadcast/edit-v1.wav) | 43.04 | 방송 이전 편집본 |
| [archive/broadcast-goal.wav](archive/broadcast-goal.wav) | 43.04 | 목표 대사 편집본 · 시간 단위 예시 포함 |
| [archive/broadcast-mix.wav](archive/broadcast-mix.wav) | 44.20 | 기존 믹스 · 시간 단위 예시 포함 |
| [department/take-01.mp3](department/take-01.mp3) | 81.28 | 10개 층 본편 시연 A |
| [department/take-02.mp3](department/take-02.mp3) | 82.08 | 10개 층 본편 시연 B |
| [atlas/take-01.mp3](atlas/take-01.mp3) | 79.60 | 아틀라스 프롤로그 A |
| [atlas/take-02.mp3](atlas/take-02.mp3) | 79.44 | 아틀라스 프롤로그 B |
| [atlas/voice.wav](atlas/voice.wav) | 132.77 | 이전 아틀라스 단독 편집본 · 퇴실 승인 포함 |
