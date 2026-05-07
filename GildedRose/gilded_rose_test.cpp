#include "gmock/gmock.h"
#include "gilded_rose.h"

using std::vector;
using std::string;

TEST(GildedRoseTest, Foo) {
    vector<Item> items;
    items.emplace_back("Foo", 0, 0);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ("Foo", app.items[0].name);
}

// ---------------------------------------------------------------------------
// 일반 아이템
// ---------------------------------------------------------------------------

TEST(GildedRoseTest, NormalItem_QualityDecreasesBy1) {
    vector<Item> items;
    items.emplace_back("Normal Item", 10, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(9, app.items[0].sellIn);
    EXPECT_EQ(19, app.items[0].quality);
}

TEST(GildedRoseTest, NormalItem_SellInZero_QualityDecreasesByTwice) {
    vector<Item> items;
    items.emplace_back("Normal Item", 0, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(-1, app.items[0].sellIn);
    EXPECT_EQ(18, app.items[0].quality);
}

TEST(GildedRoseTest, NormalItem_Expired_QualityDecreasesByTwice) {
    vector<Item> items;
    items.emplace_back("Normal Item", -1, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(-2, app.items[0].sellIn);
    EXPECT_EQ(18, app.items[0].quality);
}

TEST(GildedRoseTest, NormalItem_QualityNeverNegative_BeforeExpiry) {
    vector<Item> items;
    items.emplace_back("Normal Item", 5, 0);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(4, app.items[0].sellIn);
    EXPECT_EQ(0, app.items[0].quality);
}

TEST(GildedRoseTest, NormalItem_QualityNeverNegative_OnExpiry) {
    // 만료 당일: ①에서 1→0, ③에서 질이 0이므로 추가 감소 없음
    vector<Item> items;
    items.emplace_back("Normal Item", 0, 1);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(-1, app.items[0].sellIn);
    EXPECT_EQ(0, app.items[0].quality);
}

TEST(GildedRoseTest, NormalItem_QualityNeverNegative_AfterExpiry) {
    vector<Item> items;
    items.emplace_back("Normal Item", -1, 0);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(-2, app.items[0].sellIn);
    EXPECT_EQ(0, app.items[0].quality);
}

// ---------------------------------------------------------------------------
// Aged Brie
// ---------------------------------------------------------------------------

TEST(GildedRoseTest, AgedBrie_QualityIncreasesBy1) {
    vector<Item> items;
    items.emplace_back("Aged Brie", 10, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(9, app.items[0].sellIn);
    EXPECT_EQ(21, app.items[0].quality);
}

TEST(GildedRoseTest, AgedBrie_Expired_QualityIncreasesByTwice) {
    vector<Item> items;
    items.emplace_back("Aged Brie", 0, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(-1, app.items[0].sellIn);
    EXPECT_EQ(22, app.items[0].quality);
}

TEST(GildedRoseTest, AgedBrie_Expired_QualityIncreasesByTwice2) {
    vector<Item> items;
    items.emplace_back("Aged Brie", -1, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(-2, app.items[0].sellIn);
    EXPECT_EQ(22, app.items[0].quality);
}

TEST(GildedRoseTest, AgedBrie_QualityMaxAt50) {
    vector<Item> items;
    items.emplace_back("Aged Brie", 5, 50);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(4, app.items[0].sellIn);
    EXPECT_EQ(50, app.items[0].quality);
}

TEST(GildedRoseTest, AgedBrie_QualityCapAt50_OnExpiry) {
    // 만료 당일: ①에서 49→50, ③에서 상한 도달로 유지
    vector<Item> items;
    items.emplace_back("Aged Brie", 0, 49);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(-1, app.items[0].sellIn);
    EXPECT_EQ(50, app.items[0].quality);
}

TEST(GildedRoseTest, AgedBrie_QualityCapAt50_AlreadyMax_OnExpiry) {
    vector<Item> items;
    items.emplace_back("Aged Brie", 0, 50);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(-1, app.items[0].sellIn);
    EXPECT_EQ(50, app.items[0].quality);
}

// ---------------------------------------------------------------------------
// Sulfuras, Hand of Ragnaros
// ---------------------------------------------------------------------------

TEST(GildedRoseTest, Sulfuras_NeverChanges) {
    vector<Item> items;
    items.emplace_back("Sulfuras, Hand of Ragnaros", 0, 80);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(0, app.items[0].sellIn);
    EXPECT_EQ(80, app.items[0].quality);
}

TEST(GildedRoseTest, Sulfuras_NeverChanges_WhenExpired) {
    vector<Item> items;
    items.emplace_back("Sulfuras, Hand of Ragnaros", -1, 80);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(-1, app.items[0].sellIn);
    EXPECT_EQ(80, app.items[0].quality);
}

// ---------------------------------------------------------------------------
// Backstage passes to a TAFKAL80ETC concert
// ---------------------------------------------------------------------------

TEST(GildedRoseTest, BackstagePasses_QualityIncreasesBy1_MoreThan10Days) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 15, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(14, app.items[0].sellIn);
    EXPECT_EQ(21, app.items[0].quality);
}

TEST(GildedRoseTest, BackstagePasses_QualityIncreasesBy1_11Days) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 11, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(10, app.items[0].sellIn);
    EXPECT_EQ(21, app.items[0].quality);
}

TEST(GildedRoseTest, BackstagePasses_QualityIncreasesBy2_10Days) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 10, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(9, app.items[0].sellIn);
    EXPECT_EQ(22, app.items[0].quality);
}

TEST(GildedRoseTest, BackstagePasses_QualityIncreasesBy2_6Days) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 6, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(5, app.items[0].sellIn);
    EXPECT_EQ(22, app.items[0].quality);
}

TEST(GildedRoseTest, BackstagePasses_QualityIncreasesBy3_5Days) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 5, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(4, app.items[0].sellIn);
    EXPECT_EQ(23, app.items[0].quality);
}

TEST(GildedRoseTest, BackstagePasses_QualityIncreasesBy3_1Day) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 1, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(0, app.items[0].sellIn);
    EXPECT_EQ(23, app.items[0].quality);
}

TEST(GildedRoseTest, BackstagePasses_QualityDropsToZero_AfterConcert) {
    // sellIn=0: ①에서 +3 후 ②에서 -1→-1, ③에서 quality=0
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 0, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(-1, app.items[0].sellIn);
    EXPECT_EQ(0, app.items[0].quality);
}

TEST(GildedRoseTest, BackstagePasses_QualityCapAt50_10Days) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 10, 49);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(9, app.items[0].sellIn);
    EXPECT_EQ(50, app.items[0].quality);
}

TEST(GildedRoseTest, BackstagePasses_QualityCapAt50_5Days) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 5, 49);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(4, app.items[0].sellIn);
    EXPECT_EQ(50, app.items[0].quality);
}

TEST(GildedRoseTest, BackstagePasses_QualityCapAt50_AlreadyMax) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 5, 50);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(4, app.items[0].sellIn);
    EXPECT_EQ(50, app.items[0].quality);
}

// ---------------------------------------------------------------------------
// Conjured Mana Cake
// ---------------------------------------------------------------------------

TEST(GildedRoseTest, Conjured_QualityDecreasesByTwice) {
    vector<Item> items;
    items.emplace_back("Conjured Mana Cake", 10, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(9, app.items[0].sellIn);
    EXPECT_EQ(18, app.items[0].quality);
}

TEST(GildedRoseTest, Conjured_Expired_QualityDecreasesByFour) {
    vector<Item> items;
    items.emplace_back("Conjured Mana Cake", 0, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(-1, app.items[0].sellIn);
    EXPECT_EQ(16, app.items[0].quality);
}

TEST(GildedRoseTest, Conjured_Expired_QualityDecreasesByFour2) {
    vector<Item> items;
    items.emplace_back("Conjured Mana Cake", -1, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(-2, app.items[0].sellIn);
    EXPECT_EQ(16, app.items[0].quality);
}

TEST(GildedRoseTest, Conjured_QualityNeverNegative_BeforeExpiry) {
    vector<Item> items;
    items.emplace_back("Conjured Mana Cake", 5, 1);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(4, app.items[0].sellIn);
    EXPECT_EQ(0, app.items[0].quality);
}

TEST(GildedRoseTest, Conjured_QualityNeverNegative_OnExpiry) {
    vector<Item> items;
    items.emplace_back("Conjured Mana Cake", 0, 3);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(-1, app.items[0].sellIn);
    EXPECT_EQ(0, app.items[0].quality);
}

TEST(GildedRoseTest, Conjured_QualityNeverNegative_AlreadyZero) {
    vector<Item> items;
    items.emplace_back("Conjured Mana Cake", 5, 0);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(4, app.items[0].sellIn);
    EXPECT_EQ(0, app.items[0].quality);
}

// ---------------------------------------------------------------------------
// 복수 아이템
// ---------------------------------------------------------------------------

TEST(GildedRoseTest, MultipleItems_EachUpdatedIndependently) {
    vector<Item> items;
    items.emplace_back("Normal Item", 5, 10);
    items.emplace_back("Aged Brie", 3, 10);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(4, app.items[0].sellIn);
    EXPECT_EQ(9, app.items[0].quality);
    EXPECT_EQ(2, app.items[1].sellIn);
    EXPECT_EQ(11, app.items[1].quality);
}
