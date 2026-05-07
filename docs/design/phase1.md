# Phase 1 Design — 소규모 변경 (의미 명확화, 구조 유지)

## 목표

동작을 **전혀 바꾸지 않고** 코드 가독성만 높인다.  
if/else 구조와 로직 흐름은 원본과 동일하게 유지한다.

## 변경 파일

| 파일 | 변경 유형 |
|------|----------|
| `GildedRose/gilded_rose.cpp` | 수정 |
| `GildedRose/gilded_rose.h` | 변경 없음 |
| `GildedRose/gilded_rose_test.cpp` | 변경 없음 |

---

## 변경 1-1 — 매직 스트링 → 상수 추출

### 배경

`"Aged Brie"`, `"Sulfuras, Hand of Ragnaros"`, `"Backstage passes to a TAFKAL80ETC concert"` 세 문자열이 `updateQuality()` 안에 총 **7회** 하드코딩되어 있다.  
오타 발생 시 컴파일 오류 없이 묵묵히 잘못 동작한다.

### 위치

`gilded_rose.cpp` 상단 (`using` 선언 다음)

### 변경 내용

```cpp
// 변경 전 (없음 — 매직 스트링이 코드 안에 산재)

// 변경 후 (추가)
static const string AGED_BRIE        = "Aged Brie";
static const string SULFURAS         = "Sulfuras, Hand of Ragnaros";
static const string BACKSTAGE_PASSES = "Backstage passes to a TAFKAL80ETC concert";
```

`updateQuality()` 내부의 모든 문자열 리터럴을 상수로 교체한다.

| 원본 리터럴 | 교체 상수 | 등장 횟수 |
|------------|----------|----------|
| `"Aged Brie"` | `AGED_BRIE` | 3회 |
| `"Sulfuras, Hand of Ragnaros"` | `SULFURAS` | 3회 |
| `"Backstage passes to a TAFKAL80ETC concert"` | `BACKSTAGE_PASSES` | 2회 |

> `CONJURED`는 Phase 4에서 구현할 때 추가한다. 지금은 추가하지 않는다.

---

## 변경 1-2 — `quality - quality` → `0`

### 배경

`items[i].quality = items[i].quality - items[i].quality;` 는 항상 `0`이 되는 식이다.  
의도(Backstage passes 만료 후 quality를 0으로 초기화)가 코드에서 드러나지 않는다.

### 위치

`updateQuality()` 내 `sellIn < 0` 블록 → Backstage passes 분기

### 변경 내용

```cpp
// 변경 전
items[i].quality = items[i].quality - items[i].quality;

// 변경 후
items[i].quality = 0;
```

---

## 변경 1-3 — 산술 연산자 단순화

### 배경

`quality = quality + 1`, `quality = quality - 1`, `sellIn = sellIn - 1` 패턴이 반복된다.  
복합 대입 연산자(`++`, `--`, `+=`, `-=`)로 바꾸면 노이즈가 줄고 의도가 명확해진다.

### 변경 내용

| 원본 | 교체 | 등장 횟수 |
|------|------|----------|
| `items[i].quality = items[i].quality + 1` | `items[i].quality++` | 4회 |
| `items[i].quality = items[i].quality - 1` | `items[i].quality--` | 3회 |
| `items[i].sellIn = items[i].sellIn - 1` | `items[i].sellIn--` | 1회 |

---

## 최종 코드 (변경 후 전체)

```cpp
#include "gilded_rose.h"

using std::vector;
using std::string;

static const string AGED_BRIE        = "Aged Brie";
static const string SULFURAS         = "Sulfuras, Hand of Ragnaros";
static const string BACKSTAGE_PASSES = "Backstage passes to a TAFKAL80ETC concert";

GildedRose::GildedRose(vector<Item>& items) : items(items)
{
}

void GildedRose::updateQuality()
{
    for (int i = 0; i < items.size(); i++)
    {
        if (items[i].name != AGED_BRIE && items[i].name != BACKSTAGE_PASSES)
        {
            if (items[i].quality > 0)
            {
                if (items[i].name != SULFURAS)
                {
                    items[i].quality--;
                }
            }
        }
        else
        {
            if (items[i].quality < 50)
            {
                items[i].quality++;

                if (items[i].name == BACKSTAGE_PASSES)
                {
                    if (items[i].sellIn < 11)
                    {
                        if (items[i].quality < 50)
                        {
                            items[i].quality++;
                        }
                    }

                    if (items[i].sellIn < 6)
                    {
                        if (items[i].quality < 50)
                        {
                            items[i].quality++;
                        }
                    }
                }
            }
        }

        if (items[i].name != SULFURAS)
        {
            items[i].sellIn--;
        }

        if (items[i].sellIn < 0)
        {
            if (items[i].name != AGED_BRIE)
            {
                if (items[i].name != BACKSTAGE_PASSES)
                {
                    if (items[i].quality > 0)
                    {
                        if (items[i].name != SULFURAS)
                        {
                            items[i].quality--;
                        }
                    }
                }
                else
                {
                    items[i].quality = 0;
                }
            }
            else
            {
                if (items[i].quality < 50)
                {
                    items[i].quality++;
                }
            }
        }
    }
}
```

---

## 완료 기준

- Phase 0 테스트 26개 전부 `PASSED`
- `gilded_rose.h`, `gilded_rose_test.cpp` 변경 없음
- 빌드 경고 없음 (C4819 인코딩 경고 제외)
