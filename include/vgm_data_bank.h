#pragma once

#include <stdint.h>
#include <vector>

struct VgmDataBlock {
  uint32_t pos;
  uint32_t size;
};

// 同じデータ型の 0x67 ブロックは、ヘッダを除いた本体を順に連結して扱う。
class VgmDataBankCursor {
 public:
  void seek(uint32_t bankOffset) {
    blockIndex_ = 0;
    offset_ = bankOffset;
  }

  bool next(const std::vector<VgmDataBlock>& blocks, uint32_t& filePos) {
    // 連続する 0x8n では現在のブロックから読み進める。
    while (blockIndex_ < blocks.size()) {
      const VgmDataBlock& block = blocks[blockIndex_];
      if (offset_ < block.size) {
        filePos = block.pos + offset_++;
        return true;
      }
      offset_ -= block.size;
      ++blockIndex_;
    }
    return false;
  }

 private:
  uint32_t blockIndex_ = 0;
  uint32_t offset_ = 0;
};
