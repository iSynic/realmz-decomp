/*
 * Printing Manager no-op stubs (Classic Mac LaserWriter/ImageWriter printing).
 */
#include "MacHeaders.h"

extern "C" {
void PrOpen(void) {}
void PrClose(void) {}
void PrintDefault(THPrint) {}
Boolean PrStlDialog(THPrint) { return FALSE; }
Boolean PrJobDialog(THPrint) { return FALSE; }
TPPrPort PrOpenDoc(THPrint, TPPrPort, Ptr) { return nullptr; }
void PrCloseDoc(TPPrPort) {}
void PrOpenPage(TPPrPort, const Rect*) {}
void PrClosePage(TPPrPort) {}
}
