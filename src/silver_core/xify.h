#define XIFY_X(X,XE,V) XE(V)
#define XIFY_X_(X,XE,V) X(V)

#define XIFY_0(X, XE, V, ...) \
	XIFY_X##__VA_OPT__(_)(X, XE, V) __VA_OPT__(XIFY_1(X, XE, __VA_ARGS__))

#include "xify_gen.h"

#define XIFY_ERROR_TOO_MANY_ITEMS _Pragma("GCC error \"XIFY: too many items\"")

#define XIFY_(X, XE, ...) __VA_OPT__(XIFY_0(X, XE, __VA_ARGS__))
#define XIFY(...) XIFY_(X, X, __VA_ARGS__)
