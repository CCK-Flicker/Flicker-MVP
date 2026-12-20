# 시간 관리국 그래픽 품질 기준

아래 화면을 앞으로 제작하는 모든 그래픽의 최소 품질로 삼는다. 다른 장소나 시간대에는 그 장면에 맞는 색과 조명을 사용한다.

| 기준 장면 | 확인할 점 |
| --- | --- |
| [작업대 · 정전](graphics/workbench-dark.png) | 어두운 곳에서도 피복과 구리선이 구분되고 끊어진 위치가 읽힌다. |
| [작업대 · 점등](graphics/workbench-lit.png) | 화분의 림과 두께, 잎의 굴곡, 열매의 불규칙한 윤곽, 흙과 유약의 반사 차이가 보인다. |
| [책상](graphics/desk.png) | 나뭇결 방향이 이어지고 금속과 가죽의 광택이 다르다. 손잡이와 스탠드 관절이 실제로 연결돼 있다. |
| [037호 숙소](graphics/quarters.png) | 침구와 커튼이 중력과 지지점을 따라 접힌다. 사용 흔적과 개인 물품이 이동 경로를 가리지 않는다. |

## 제작과 검수

1. 플레이어가 볼 거리에서 윤곽과 비례를 먼저 잡는다. 반복 소품은 [공통 메시](../native/PropMeshes.h), [재질 목록](../native/Scene.h), [셰이더](../native/Shader.hlsl.inc)를 활용한다. 재질 경계, 반사, 마모는 물체의 구조와 쓰임에 맞춘다.
2. 인물과 움직이는 물체는 관절, 무게, 접촉 지점을 확인한다. 시간 전송 전·중·후에 물체가 뜨거나 겹치지 않고 조명과 그림자가 상태를 따라가야 한다.
3. UI와 효과는 배경 위에서 읽히고 중요한 단서를 가리지 않아야 한다. 티저는 최종 편집본을 휴대폰 크기에서도 확인한다. 압축 후에도 물체의 변화와 자막이 구분돼야 한다.
4. 같은 카메라와 조명에서 수정 전후를 비교한다. 근접 화면에서 면이 꺾이거나 무늬가 끊기는지, 움직일 때 표면이 떨리거나 윤곽선이 번지는지 확인한다. 공통 렌더러를 변경했다면 여러 구간에서 확인한다.

Release 빌드 후 프로젝트 루트에서 다음 명령으로 대표 화면을 다시 캡처한다.

```powershell
ctest --test-dir build -C Release -R "^(stage1_walk|prologue_walk)$" --output-on-failure
```

작업대와 책상은 Stage 1에 있다. 테스트 `stage1_walk`가 생성하는 기상 장면(stage1-waking.png, stage1-rising.png), 조작 화면(stage1-start.png, stage1-help.png, stage1-transfer.png), 작업대와 책상(stage1-wire-close.png, stage1-light.png, stage1-desk.png)을 확인한다. 숙소는 `prologue_walk`의 dorm.png로 확인한다. 모두 build/에 저장된다.
