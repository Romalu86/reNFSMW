#include "../../indep/tools/attribsys/runtime/attribsys.h"

void PcCollectAttribGarbage()
{ Attrib::Database::Get()->CollectGarbage(); }
