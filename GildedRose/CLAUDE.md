# Gilded Rose — 프로젝트 가이드

## 리팩토링 계획

전체 계획: [`../docs/plan.md`](../docs/plan.md)

## Phase 작업 흐름

각 Phase는 반드시 아래 순서로 진행한다.

1. **Design 문서 작성** — `docs/design/phaseN.md`
2. **사람이 Design 검토** — 승인 전까지 구현 진행 금지
3. **구현** — Design 문서 대로 코드 작성
4. **사람이 코드 검토** — 승인 후 다음 Phase로 이동

Design 문서 위치: `../docs/design/`

## 테스트 커버리지 측정

```
'C:\Program Files\OpenCppCoverage\OpenCppCoverage.exe' --sources C:*.cpp --export_type=html:coverage -- .\x64\Debug\GildedRose.exe
```

결과 리포트: `.\Coverage\` 디렉토리
