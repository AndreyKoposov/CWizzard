#ifndef OPERATORS_H
#define OPERATORS_H

#include "value.h"


Value operator_plus(Value left, Value right);

Value operator_neg(Value term);
Value operator_not(Value term);


#endif