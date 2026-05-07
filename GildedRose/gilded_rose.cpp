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
