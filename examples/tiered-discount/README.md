# Tiered discount

Shopify's "Create a tiered discount based on line subtotals" [example](https://shopify.dev/docs/api/functions/latest/discount), in Blood. Each cart line of $100, $200 or $300 and up gets $10, $40 or $60 off.

Wasm instructions, counted by Shopify's `function-runner`. Fewer is better, and the limit is 11M for carts of up to 200 lines.

| | 4 lines | 200 lines | Share of the limit at 200 lines |
|---|---|---|---|
| JavaScript | 503,011 | 18,038,794 | 164% |
| Rust (`opt-level = "z"`, Shopify's template) | 60,029 | 2,761,234 | 25% |
| Rust (`opt-level = 3`) | 56,366 | 2,591,366 | 24% |
| Blood | 54,222 | 2,447,620 | 22% |

These are local runs from December 2026, and Blood hasn't run in a store. The result is for this function: Rust is still ahead on some others, such as a "buy X get Y" discount.

## Build and run

From this folder:

```sh
blood build tiered_discount.cart_lines_discounts_generate_run_export \
  --target wasm32-unknown-unknown --emit cdylib -o dist/function.wasm
shopify_function_trampoline -i dist/function.wasm -o dist/function.trampolined.wasm
function-runner -f dist/function.trampolined.wasm \
  -e cart_lines_discounts_generate_run -i inputs/lines200.json
```

## The versions compared

`comparison/` holds the Rust and JavaScript versions. Shopify's page gives JavaScript different tiers and a different selection strategy, so the JavaScript here uses Rust's. All three return the same discounts, comparing amounts as numbers.

- **Tools:** function-runner 9.2.4, trampoline 2.0.1, Blood 0.0.22, Rust 1.100.1, `shopify_function` 2.3.0, Javy 9.1.0 with Shopify's Javy plugin v4.
- **Rust:** `cargo build --release --target wasm32-unknown-unknown` (`--profile o3` for the last Rust row), then binaryen 123's `wasm-opt -Oz` and the trampoline, as Shopify CLI does.
- **JavaScript:** bundled with esbuild, then `javy build -C dynamic` with the plugin, `world.wit` and the `shopify-function` world.
- **Blood:** the default build and the trampoline, without `wasm-opt`.
