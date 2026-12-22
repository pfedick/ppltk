/*******************************************************************************
 * This file is part of "Patrick's Programming Library Toolkit", ppltk.
 * Web: https://github.com/pfedick/ppltk
 *
 *******************************************************************************
 * Copyright (c) 2024, Patrick Fedick <patrick@pfp.de>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDER AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER AND CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
 * THE POSSIBILITY OF SUCH DAMAGE.
 *******************************************************************************/

#include "LayoutSolver.h"
#include <algorithm>

namespace ppltk
{

static void distributeExtraSpace(std::vector<Layout1DItem>& items, const std::vector<size_t>& indices, int& remaining)
{
    if (remaining <= 0 || indices.empty()) return;

    std::vector<size_t> active = indices;
    while (remaining > 0 && !active.empty()) {
        // stretch <= 0 heisst: das Item absorbiert nur uebrigen Platz,
        // wenn kein anderes Item Aufnahmeraeume hat
        int totalWeight = 0;
        for (size_t idx : active) {
            if (items[idx].finalSize < items[idx].maxSize && items[idx].stretch > 0) {
                totalWeight += items[idx].stretch;
            }
        }
        std::vector<size_t> fallback;
        if (totalWeight <= 0) {
            // kein Item mit positivem Stretch: gleichmaessig unter allen
            // Items mit Aufnahmeraum verteilen
            for (size_t idx : active) {
                if (items[idx].finalSize < items[idx].maxSize) fallback.push_back(idx);
            }
            if (fallback.empty()) break;
            // alle Items im Fallback haben stretch <= 0 und erhalten
            // unten weight 1, totalWeight ist ihre Anzahl
            active = fallback;
            totalWeight = static_cast<int>(active.size());
        }

        int distributedThisRound = 0;
        std::vector<size_t> nextActive;
        int pool = remaining;

        for (size_t i = 0; i < active.size(); ++i) {
            size_t idx = active[i];
            Layout1DItem& item = items[idx];
            int headroom = item.maxSize - item.finalSize;
            if (headroom <= 0) continue;

            int weight = item.stretch > 0 ? item.stretch : 1;
            int share = (pool * weight) / totalWeight;
            if (share == 0 && remaining - distributedThisRound > 0) share = 1;
            if (share > remaining - distributedThisRound) share = remaining - distributedThisRound;
            if (share > headroom) share = headroom;

            item.finalSize += share;
            distributedThisRound += share;

            if (item.finalSize < item.maxSize) {
                nextActive.push_back(idx);
            }
        }

        if (distributedThisRound == 0) break;
        remaining -= distributedThisRound;
        active.swap(nextActive);
    }
}

void solveLayout1D(std::vector<Layout1DItem>& items, int startPos, int availableLength, int spacing)
{
    if (items.empty()) return;

    int n = (int)items.size();
    int totalSpacing = (n > 1) ? spacing * (n - 1) : 0;
    int available = availableLength - totalSpacing;
    if (available < 0) available = 0;

    int sum = 0;
    bool hasExpandableSpacerOrMax = false;
    std::vector<size_t> maxIndices;
    std::vector<size_t> minIndices;

    for (size_t i = 0; i < items.size(); ++i) {
        Layout1DItem& item = items[i];
        int minVal = std::max(0, item.minSize);
        int maxVal = (item.maxSize > 0) ? std::max(minVal, item.maxSize) : 65535;
        int hintVal = std::clamp(std::max(minVal, item.sizeHint), minVal, maxVal);

        item.minSize = minVal;
        item.maxSize = maxVal;
        item.sizeHint = hintVal;

        if (item.policy == SizePolicy::Fixed) {
            item.finalSize = hintVal;
        } else {
            item.finalSize = minVal;
            if (item.policy == SizePolicy::Maximum) {
                hasExpandableSpacerOrMax = true;
                maxIndices.push_back(i);
            } else {
                minIndices.push_back(i);
            }
        }
        sum += item.finalSize;
    }

    int remaining = available - sum;

    // Step 1: Grow flexible items from minSize up to sizeHint
    if (remaining > 0) {
        int totalNeed = 0;
        for (const Layout1DItem& item : items) {
            if (item.policy != SizePolicy::Fixed && item.finalSize < item.sizeHint) {
                totalNeed += (item.sizeHint - item.finalSize);
            }
        }
        if (totalNeed > 0) {
            if (remaining >= totalNeed) {
                for (Layout1DItem& item : items) {
                    if (item.policy != SizePolicy::Fixed && item.finalSize < item.sizeHint) {
                        item.finalSize = item.sizeHint;
                    }
                }
                remaining -= totalNeed;
            } else {
                int pool = remaining;
                for (Layout1DItem& item : items) {
                    if (item.policy != SizePolicy::Fixed && item.finalSize < item.sizeHint && remaining > 0) {
                        int need = item.sizeHint - item.finalSize;
                        int add = (pool * need) / totalNeed;
                        if (add > remaining) add = remaining;
                        if (add > need) add = need;
                        item.finalSize += add;
                        remaining -= add;
                    }
                }
                for (Layout1DItem& item : items) {
                    if (remaining <= 0) break;
                    if (item.policy != SizePolicy::Fixed && item.finalSize < item.sizeHint) {
                        item.finalSize++;
                        remaining--;
                    }
                }
            }
        }
    }

    // Step 2: Distribute remaining space beyond sizeHint
    if (remaining > 0) {
        if (hasExpandableSpacerOrMax) {
            distributeExtraSpace(items, maxIndices, remaining);
        } else {
            distributeExtraSpace(items, minIndices, remaining);
        }
    }

    // Step 3: Assign positions
    int pos = startPos;
    for (Layout1DItem& item : items) {
        item.finalPos = pos;
        pos += item.finalSize + spacing;
    }
}

} // namespace ppltk
