// @ts-check

import { ProductDiscountSelectionStrategy } from "../generated/api";

const TIERS = [
  { threshold: 100, discount: 10 },
  { threshold: 200, discount: 40 },
  { threshold: 300, discount: 60 },
];

export function cartLinesDiscountsGenerateRun(input) {
  if (!input.cart.lines.length) {
    return { operations: [] };
  }

  return input.cart.lines.reduce((runResult, cartLine) => {
    const tier = getTier(cartLine.cost.subtotalAmount.amount);
    if (tier) {
      runResult.operations.push({
        productDiscountsAdd: {
          candidates: [
            {
              message: `${tier.discount}$ off`,
              targets: [{ cartLine: { id: cartLine.id } }],
              value: {
                fixedAmount: {
                  amount: tier.discount,
                  appliesToEachItem: false,
                },
              },
            },
          ],
          selectionStrategy: ProductDiscountSelectionStrategy.All,
        },
      });
    }
    return runResult;
  }, { operations: [] });
}

function getTier(cost) {
  return [...TIERS].reverse().find((tier) => cost >= tier.threshold);
}
