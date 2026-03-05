#include <binaryen-c.h>
#include <fstream>
#include <vector>

// "hello world" type example: create a function that adds two i32s and returns
// the result

int main() {
  BinaryenModuleRef module = BinaryenModuleCreate();
  const char *segmentNames[] = {"0"};
  const char *segmentDatas[] = {"hello, world"};
  bool segmentPassives[] = {false};
  BinaryenExpressionRef segmentOffsets[] = {
      BinaryenConst(module, BinaryenLiteralInt32(14))};
  BinaryenIndex segmentSizes[] = {12};
  BinaryenSetMemory(module, 1, 256, "mem", segmentNames, segmentDatas,
                    segmentPassives, segmentOffsets, segmentSizes, 1, false, 0,
                    "0");

  BinaryenAddDataSegment(module, "seg", "0", false,
                         BinaryenConst(module, BinaryenLiteralInt32(0)),
                         "data segment 3", 14);

  // Create a function type for  i32 (i32, i32)
  BinaryenType ii[2] = {BinaryenTypeInt32(), BinaryenTypeInt32()};
  BinaryenType params = BinaryenTypeCreate(ii, 0);
  BinaryenType results = BinaryenTypeNone();

  // Get the 0 and 1 arguments, and add them
  BinaryenExpressionRef x = BinaryenLocalGet(module, 0, BinaryenTypeInt32()),
                        y = BinaryenLocalGet(module, 1, BinaryenTypeInt32());
  BinaryenExpressionRef add = BinaryenBinary(module, BinaryenAddInt32(), x, y);

  BinaryenExpressionRef c = BinaryenConst(module, BinaryenLiteralInt32(14));
  BinaryenExpressionRef call =
      BinaryenCall(module, "log", &c, 1, BinaryenTypeNone());

  BinaryenFunctionRef adder =
      BinaryenAddFunction(module, "_start", params, results, NULL, 0, call);

  BinaryenType i[2] = {BinaryenTypeInt32()};
  BinaryenType params1 = BinaryenTypeCreate(i, 1);
  BinaryenType resultsVoid = BinaryenTypeNone();
  BinaryenAddFunctionImport(module, "log", "env", "log", params1, resultsVoid);

  BinaryenAddFunctionExport(module, "_start", "_start");

  std::vector<char> wasm;
  wasm.resize(4096);
  size_t wasm_size = BinaryenModuleWrite(module, wasm.data(), wasm.size());

  // Save the wasm binary to a file
  std::ofstream outFile("build/test.wasm", std::ios::binary);
  outFile.write(wasm.data(), wasm_size);
  outFile.close();

  // Print it out
  BinaryenModulePrint(module);

  // Clean up the module, which owns all the objects we created above
  BinaryenModuleDispose(module);

  return 0;
}