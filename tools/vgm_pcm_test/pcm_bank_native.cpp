// c++ -std=c++11 -UNDEBUG -Iinclude tools/vgm_pcm_test/pcm_bank_native.cpp -o pcm_bank_test
#ifdef NDEBUG
#error "Build this test with assertions enabled (-UNDEBUG)."
#endif
#include <cassert>

#include "vgm_data_bank.h"

int main() {
  VgmDataBankCursor cursor;
  uint32_t pos = 0;
  std::vector<VgmDataBlock> bank;
  assert(!cursor.next(bank, pos));

  // 同一の VGM 1.50 でも命令列の開始位置が異なる。0x67 のヘッダは 7 バイト。
  for (uint32_t start : {0x40u, 0x100u}) {
    bank = {{start + 7, 3}};
    cursor.seek(0);
    assert(cursor.next(bank, pos) && pos == start + 7);
    assert(cursor.next(bank, pos) && pos == start + 8);
    cursor.seek(2);
    assert(cursor.next(bank, pos) && pos == start + 9);
    assert(!cursor.next(bank, pos));
  }

  // 別の命令や空ブロックを挟んでも、バンク内では連続する。
  bank = {{0x107, 2}, {0x110, 0}, {0x150, 3}};
  cursor.seek(1);
  assert(cursor.next(bank, pos) && pos == 0x108);
  assert(cursor.next(bank, pos) && pos == 0x150);
  cursor.seek(4);
  assert(cursor.next(bank, pos) && pos == 0x152);
  assert(!cursor.next(bank, pos));
  bank.push_back({0x180, 2});
  assert(cursor.next(bank, pos) && pos == 0x180);
  cursor.seek(UINT32_MAX);
  assert(!cursor.next(bank, pos));
  cursor.seek(0);
  assert(cursor.next(bank, pos) && pos == 0x107);
}
