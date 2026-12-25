# Shopify Functions in Blood

An SDK for writing [Shopify Functions](https://shopify.dev/docs/api/functions/latest) in [Blood](https://github.com/anomalyco/blood). It's a proof of concept: Blood is early pre-alpha, and nothing here has run in a store yet.

| Path | What it is |
|---|---|
| `src/sf.blood` | The SDK, namespace `sf`: reads the input, writes the output, logs |
| `src/fake.blood` | `sf.Host.Fake`, which stands in for Shopify in tests |
| `src/random.blood` | Random JSON values for the inputs that generated code draws in tests |
| `imports.c` | Gives the host calls the Wasm module name Shopify expects, which Blood 0.0.22 can't do itself |
| `shopify_function.h` | Shopify's ABI header |
| `examples/sdk-example` | The two targets that Shopify's `sdk_example_test` calls |
| `examples/tiered-discount` | Shopify's tiered discount, with Rust and JavaScript versions and instruction counts |
| `examples/cart-checkout-validation` | The same rule as Shopify's Rust template |

## Write a function

A function takes its typed input and returns its result. Generated code reads the one and writes the other.

```rust
pub fn cart_validations_generate_run(
    input: CartValidationsGenerateRunInput,
) -> CartValidationsGenerateRunResult needs { sf.Host } {
```

It can only use what `needs` lists, so reading a clock or a file here is a compile error.

## Test it

`blood test` runs functions natively on `sf.Host.Fake`, without a Wasm build or Shopify CLI. Generated input types have two functions for this: `parse` reads JSON, and `random` draws an input that your query could return.

```rust
test "no line is discounted below zero, in any cart" {
    verify.property(seed: 1, trials: 1000) { mut t =>
        provide { sf.Host.Fake } {
            let input = CartLinesDiscountsGenerateRunInput.random(mut t)
            // Run the function on `input`, and return whether the rule holds.
        }
    }
}
```

When a rule breaks, Blood shrinks the input and prints the smallest one it found. See `examples/tiered-discount/src/main_tests.blood`. A function that traps stops the test before that: you get the line that trapped, but not the input.

`sf.Host.Fake` follows Shopify's host for reads, and refuses an output with the wrong number of fields or items. It has no instruction, memory or output limits, so check the Wasm build with `function-runner` too.

## Build

You need Blood 0.0.22, Clang with wasm32 support and `wasm-ld`. On macOS, run `brew install llvm lld`, because Apple's Clang can't target wasm32.

```sh
blood check
cd examples/cart-checkout-validation
blood build cart_validation.cart_validations_generate_run_export \
  --target wasm32-unknown-unknown --emit cdylib -o dist/function.wasm
```

In `shopify.extension.toml`, set `wasm_opt = false` under `[extensions.build]`. Shopify CLI's `wasm-opt` step refuses the SIMD instructions that Blood emits by default. Whether Shopify's servers accept SIMD is untested. To build without it, put `env BLOOD_CPU=-mno-simd128` before the command.

## Generated code

`src/schema.blood` in each example comes from `shopify-function-codegen --language blood`, which is on the `blood-testable-functions` branch of `davejcameron/shopify-function-wasm-api`:

```sh
cd examples/cart-checkout-validation
node ../../../shopify-function-wasm-api/codegen/dist/src/index.js \
  --language blood --blood-namespace cart_validation \
  --query cart_validations_generate_run.graphql --output src
```

## Test the SDK

In a `shopify-function-wasm-api` checkout, with the path of the `sdk-example` build:

```sh
SHOPIFY_FUNCTION_SDK_WASM=/path/to/sdk-example/dist/function.wasm \
  cargo test -p integration_tests --test sdk_example_test
```
