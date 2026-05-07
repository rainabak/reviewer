# Phase 3 Design — 전략 패턴 도입

## 목표

새 아이템 유형 추가 시 `updateQuality()` 본문을 수정하지 않아도 되는 구조를 만든다.  
Phase 4의 Conjured 구현은 전략 클래스 하나와 `makeStrategy` 한 줄 추가만으로 완성된다.

## 변경 파일

| 파일 | 변경 유형 |
|------|----------|
| `GildedRose/gilded_rose.cpp` | 수정 |
| `GildedRose/gilded_rose.h` | 변경 없음 |
| `GildedRose/gilded_rose_test.cpp` | 변경 없음 |

---

## 설계 결정

### 전략 클래스의 위치

`UpdateStrategy` 와 그 구현체들을 `gilded_rose.cpp` 내부에만 둔다.  
헤더에 노출하지 않는 이유: 전략은 `GildedRose::updateQuality()` 의 **구현 세부사항**이며, 외부(테스트 포함)에서 직접 참조할 필요가 없다.

### Phase 2 함수의 처리

| Phase 2 함수 | Phase 3 처리 |
|---|---|
| `isAgedBrie` / `isSulfuras` / `isBackstagePasses` | **제거** — `makeStrategy` 가 직접 이름 비교로 대체 |
| `updateNormalItem` / `updateAgedBrie` / `updateBackstagePasses` | **제거** — 각 전략 클래스의 `update()` 로 이전 |
| `increaseQuality` / `decreaseQuality` | **유지** — 전략 구현체에서 공용으로 사용 |

---

## 변경 3-1 — UpdateStrategy 인터페이스

```cpp
class UpdateStrategy
{
public:
    virtual void update(Item& item) = 0;
    virtual ~UpdateStrategy() = default;
};
```

`gilded_rose.cpp` 내 `static` 상수 선언 다음에 위치한다.

---

## 변경 3-2 — 유형별 전략 클래스

각 클래스의 `update()` 본문은 Phase 2의 유형별 함수와 동일하다.

```cpp
class SulfurasStrategy : public UpdateStrategy
{
public:
    void update(Item& /*item*/) override {}
};

class NormalItemStrategy : public UpdateStrategy
{
public:
    void update(Item& item) override
    {
        decreaseQuality(item);
        item.sellIn--;
        if (item.sellIn < 0)
            decreaseQuality(item);
    }
};

class AgedBrieStrategy : public UpdateStrategy
{
public:
    void update(Item& item) override
    {
        increaseQuality(item);
        item.sellIn--;
        if (item.sellIn < 0)
            increaseQuality(item);
    }
};

class BackstagePassesStrategy : public UpdateStrategy
{
public:
    void update(Item& item) override
    {
        increaseQuality(item);
        if (item.sellIn < 11) increaseQuality(item);
        if (item.sellIn < 6)  increaseQuality(item);
        item.sellIn--;
        if (item.sellIn < 0)
            item.quality = 0;
    }
};
```

---

## 변경 3-3 — makeStrategy 팩토리

```cpp
static unique_ptr<UpdateStrategy> makeStrategy(const Item& item)
{
    if (item.name == SULFURAS)         return make_unique<SulfurasStrategy>();
    if (item.name == AGED_BRIE)        return make_unique<AgedBrieStrategy>();
    if (item.name == BACKSTAGE_PASSES) return make_unique<BackstagePassesStrategy>();
    return make_unique<NormalItemStrategy>();
}
```

추가 헤더: `gilded_rose.cpp` 상단에 `#include <memory>` 추가.  
`using` 선언 추가: `using std::unique_ptr;`, `using std::make_unique;`

---

## 변경 3-4 — updateQuality 단순화

```cpp
void GildedRose::updateQuality()
{
    for (auto& item : items)
        makeStrategy(item)->update(item);
}
```

Phase 4에서 Conjured를 추가할 때 이 함수는 **수정하지 않는다**.

---

## 최종 코드 (변경 후 전체)

```cpp
#include "gilded_rose.h"
#include <memory>

using std::vector;
using std::string;
using std::unique_ptr;
using std::make_unique;

static const string AGED_BRIE        = "Aged Brie";
static const string SULFURAS         = "Sulfuras, Hand of Ragnaros";
static const string BACKSTAGE_PASSES = "Backstage passes to a TAFKAL80ETC concert";

static void increaseQuality(Item& item) { if (item.quality < 50) item.quality++; }
static void decreaseQuality(Item& item) { if (item.quality > 0)  item.quality--; }

class UpdateStrategy
{
public:
    virtual void update(Item& item) = 0;
    virtual ~UpdateStrategy() = default;
};

class SulfurasStrategy : public UpdateStrategy
{
public:
    void update(Item& /*item*/) override {}
};

class NormalItemStrategy : public UpdateStrategy
{
public:
    void update(Item& item) override
    {
        decreaseQuality(item);
        item.sellIn--;
        if (item.sellIn < 0)
            decreaseQuality(item);
    }
};

class AgedBrieStrategy : public UpdateStrategy
{
public:
    void update(Item& item) override
    {
        increaseQuality(item);
        item.sellIn--;
        if (item.sellIn < 0)
            increaseQuality(item);
    }
};

class BackstagePassesStrategy : public UpdateStrategy
{
public:
    void update(Item& item) override
    {
        increaseQuality(item);
        if (item.sellIn < 11) increaseQuality(item);
        if (item.sellIn < 6)  increaseQuality(item);
        item.sellIn--;
        if (item.sellIn < 0)
            item.quality = 0;
    }
};

static unique_ptr<UpdateStrategy> makeStrategy(const Item& item)
{
    if (item.name == SULFURAS)         return make_unique<SulfurasStrategy>();
    if (item.name == AGED_BRIE)        return make_unique<AgedBrieStrategy>();
    if (item.name == BACKSTAGE_PASSES) return make_unique<BackstagePassesStrategy>();
    return make_unique<NormalItemStrategy>();
}

GildedRose::GildedRose(vector<Item>& items) : items(items)
{
}

void GildedRose::updateQuality()
{
    for (auto& item : items)
        makeStrategy(item)->update(item);
}
```

---

## Phase 4 확장 시 변경 범위 (미리보기)

```cpp
// 추가할 것 (gilded_rose.cpp)
static const string CONJURED = "Conjured Mana Cake";

class ConjuredStrategy : public UpdateStrategy
{
public:
    void update(Item& item) override
    {
        decreaseQuality(item);
        decreaseQuality(item);
        item.sellIn--;
        if (item.sellIn < 0)
        {
            decreaseQuality(item);
            decreaseQuality(item);
        }
    }
};

// makeStrategy 에 한 줄 추가
if (item.name == CONJURED) return make_unique<ConjuredStrategy>();

// updateQuality 는 수정 없음
```

---

## 완료 기준

- Phase 0 테스트 26개 전부 `PASSED`
- `gilded_rose.h`, `gilded_rose_test.cpp` 변경 없음
- 빌드 경고 없음 (C4819 제외)
