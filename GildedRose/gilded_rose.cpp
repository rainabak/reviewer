#include "gilded_rose.h"

using std::vector;
using std::string;

static const string AGED_BRIE        = "Aged Brie";
static const string SULFURAS         = "Sulfuras, Hand of Ragnaros";
static const string BACKSTAGE_PASSES = "Backstage passes to a TAFKAL80ETC concert";

static bool isAgedBrie(const Item& item)       { return item.name == AGED_BRIE; }
static bool isSulfuras(const Item& item)        { return item.name == SULFURAS; }
static bool isBackstagePasses(const Item& item) { return item.name == BACKSTAGE_PASSES; }

static void increaseQuality(Item& item) { if (item.quality < 50) item.quality++; }
static void decreaseQuality(Item& item) { if (item.quality > 0)  item.quality--; }

static void updateNormalItem(Item& item)
{
    decreaseQuality(item);
    item.sellIn--;
    if (item.sellIn < 0)
        decreaseQuality(item);
}

static void updateAgedBrie(Item& item)
{
    increaseQuality(item);
    item.sellIn--;
    if (item.sellIn < 0)
        increaseQuality(item);
}

static void updateBackstagePasses(Item& item)
{
    increaseQuality(item);
    if (item.sellIn < 11) increaseQuality(item);
    if (item.sellIn < 6)  increaseQuality(item);
    item.sellIn--;
    if (item.sellIn < 0)
        item.quality = 0;
}

GildedRose::GildedRose(vector<Item>& items) : items(items)
{
}

void GildedRose::updateQuality()
{
    for (auto& item : items)
    {
        if      (isSulfuras(item))        { /* 변화 없음 */ }
        else if (isAgedBrie(item))        { updateAgedBrie(item); }
        else if (isBackstagePasses(item)) { updateBackstagePasses(item); }
        else                              { updateNormalItem(item); }
    }
}
