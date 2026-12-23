#ifndef OPERATORS_H
#define OPERATORS_H

#include "value.h"


Value operator_plus(Value left, Value right, size_t row, size_t col);
Value operator_minus(Value left, Value right, size_t row, size_t col);
Value operator_mul(Value left, Value right, size_t row, size_t col);
Value operator_divide(Value left, Value right, size_t row, size_t col);
Value operator_eq(Value left, Value right, size_t row, size_t col);
Value operator_les(Value left, Value right, size_t row, size_t col);
Value operator_gre(Value left, Value right, size_t row, size_t col);
Value operator_le(Value left, Value right, size_t row, size_t col);
Value operator_ge(Value left, Value right, size_t row, size_t col);
Value operator_neq(Value left, Value right, size_t row, size_t col);
Value operator_and(Value left, Value right, size_t row, size_t col);
Value operator_or(Value left, Value right, size_t row, size_t col);

Value operator_neg(Value term, size_t row, size_t col);
Value operator_not(Value term, size_t row, size_t col);


#endif