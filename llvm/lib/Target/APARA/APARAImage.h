//===-- APARAImage.h - APARA image layout / islands / code labels (B2-B4) --===//
#ifndef LLVM_LIB_TARGET_APARA_APARAIMAGE_H
#define LLVM_LIB_TARGET_APARA_APARAIMAGE_H
#include <string>
#include <vector>
namespace llvm {
namespace APARAImage {
// the bundled .mcode text of a whole module -> the final image text (widened, islands, code labels resolved);
// Words = image size in words (pads included), InRange = every branch reaches; Err = unresolvable code label
std::string finish(const std::string &Text, std::string &Err, int &Words, bool &InRange);
} // namespace APARAImage
} // namespace llvm
#endif
