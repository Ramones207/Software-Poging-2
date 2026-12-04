#ifndef __MIDDLE_H__
#define __MIDDLE_H__

#include "Structure.h"

//external functions
extern int ParseData(char* pString);
extern int getPackage(PACKAGE* pdata);

//internal prototypes
int checkUndefined(int a, ...);

#endif /* __MIDDLE_H__ */