use crate::schema;
use shopify_function::prelude::*;
use shopify_function::Result;

const TIERS: [(Decimal, i32); 3] = [
    (Decimal(100.0), 10),
    (Decimal(200.0), 40),
    (Decimal(300.0), 60),
];

#[shopify_function]
fn cart_lines_discounts_generate_run(
    input: schema::cart_lines_discounts_generate_run::Input,
) -> Result<schema::CartLinesDiscountsGenerateRunResult> {
    let mut operations = vec![];

    for line in input.cart().lines() {
        let cost = line.cost().subtotal_amount().amount();
        if let Some(tier) = get_tier(cost) {
            let discount = tier.1;
            operations.push(schema::CartOperation::ProductDiscountsAdd(
                schema::ProductDiscountsAddOperation {
                    candidates: vec![schema::ProductDiscountCandidate {
                        targets: vec![schema::ProductDiscountCandidateTarget::CartLine(
                            schema::CartLineTarget {
                                id: line.id().clone(),
                                quantity: None,
                            },
                        )],
                        value: schema::ProductDiscountCandidateValue::FixedAmount(
                            schema::ProductDiscountCandidateFixedAmount {
                                amount: Decimal(discount.into()),
                                applies_to_each_item: Some(false),
                            },
                        ),
                        message: Some(format!("{}$ off", discount)),
                        associated_discount_code: None,
                        prerequisites: None,
                    }],
                    selection_strategy: schema::ProductDiscountSelectionStrategy::All,
                },
            ));
        }
    }

    Ok(schema::CartLinesDiscountsGenerateRunResult { operations })
}

fn get_tier(cost: &Decimal) -> Option<(Decimal, i32)> {
    TIERS
        .iter()
        .rev()
        .find(|(threshold, _)| cost.ge(threshold))
        .copied()
}
