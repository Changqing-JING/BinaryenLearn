#include <binaryen-c.h>
#include <fstream>
#include <vector>

// Example: call an imported function that returns (i32, i32, i32),
// then add all three values and return the sum.

int main() {
  BinaryenModuleRef module = BinaryenModuleCreate();

  // Enable the WebAssembly multi-value proposal
  BinaryenModuleSetFeatures(module, BinaryenFeatureMultivalue());

  BinaryenType i32 = BinaryenTypeInt32();

  // Build the multi-value return type: (i32, i32, i32)
  BinaryenType triple[3] = {i32, i32, i32};
  BinaryenType tripleI32 = BinaryenTypeCreate(triple, 3);

  // Register the import: env.get_values() -> (i32, i32, i32)
  BinaryenAddFunctionImport(module, "get_values", "env", "get_values",
                            BinaryenTypeNone(), tripleI32);

  // --- Build the function body ---

  // 1. Call get_values and store the tuple result in local 0
  BinaryenExpressionRef call =
      BinaryenCall(module, "get_values", NULL, 0, tripleI32);
  BinaryenExpressionRef setLocal = BinaryenLocalSet(module, 0, call);

  // 2. Extract each i32 from local 0
  BinaryenExpressionRef v0 = BinaryenTupleExtract(
      module, BinaryenLocalGet(module, 0, tripleI32), 0);
  BinaryenExpressionRef v1 = BinaryenTupleExtract(
      module, BinaryenLocalGet(module, 0, tripleI32), 1);
  BinaryenExpressionRef v2 = BinaryenTupleExtract(
      module, BinaryenLocalGet(module, 0, tripleI32), 2);

  // 3. Add all three: (v0 + v1) + v2
  BinaryenExpressionRef sum = BinaryenBinary(
      module, BinaryenAddInt32(),
      BinaryenBinary(module, BinaryenAddInt32(), v0, v1), v2);

  // 4. Block: execute setLocal then return sum
  BinaryenExpressionRef bodyExprs[2] = {setLocal, sum};
  BinaryenExpressionRef body =
      BinaryenBlock(module, NULL, bodyExprs, 2, i32);

  // Function: () -> i32, with one tuple-typed local to hold the call result
  BinaryenType localTypes[1] = {tripleI32};
  BinaryenAddFunction(module, "add_imported_values", BinaryenTypeNone(), i32,
                      localTypes, 1, body);

  BinaryenAddFunctionExport(module, "add_imported_values",
                            "add_imported_values");

  BinaryenModuleValidate(module);
  BinaryenModulePrint(module);

  // Write the wasm binary
  std::vector<char> wasm(65536);
  size_t wasm_size = BinaryenModuleWrite(module, wasm.data(), wasm.size());

  std::ofstream outFile("build/test.wasm", std::ios::binary);
  outFile.write(wasm.data(), wasm_size);
  outFile.close();

  BinaryenModuleDispose(module);
  return 0;
}