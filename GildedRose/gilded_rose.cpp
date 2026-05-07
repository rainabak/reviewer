#include "gilded_rose.h"
#include <memory>

using std::vector;
using std::string;
using std::unique_ptr;
using std::make_unique;

static const string AGED_BRIE        = "Aged Brie";
static const string SULFURAS         = "Sulfuras, Hand of Ragnaros";
static const string BACKSTAGE_PASSES = "Backstage passes to a TAFKAL80ETC concert";
static const string CONJURED         = "Conjured Mana Cake";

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

static unique_ptr<UpdateStrategy> makeStrategy(const Item& item)
{
    if (item.name == SULFURAS)         return make_unique<SulfurasStrategy>();
    if (item.name == AGED_BRIE)        return make_unique<AgedBrieStrategy>();
    if (item.name == BACKSTAGE_PASSES) return make_unique<BackstagePassesStrategy>();
    if (item.name == CONJURED)         return make_unique<ConjuredStrategy>();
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
