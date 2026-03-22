// Run the generated wasm module.
// The wasm imports env.get_values() -> (i32, i32, i32) and exports
// add_imported_values() -> i32 which returns the sum of the three values.
//
// Usage: node run.js

const fs = require("fs");
const path = require("path");

const wasmBuffer = fs.readFileSync(path.join(__dirname, "build/test.wasm"));

const importObject = {
  env: {
    // Return three i32 values as an array (WebAssembly multi-value JS API)
    get_values: () => [10, 20, 30],
  },
};

WebAssembly.instantiate(wasmBuffer, importObject).then(({ instance }) => {
  const result = instance.exports.add_imported_values();
  console.log("10 + 20 + 30 =", result); // expected: 60
});
