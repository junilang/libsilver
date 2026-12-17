#define Alc_ZERO_DEFAULT LIBSILVER_SAFE

#ifndef Alc_ZERO
	#define Alc_ZERO Alc_ZERO_DEFAULT
#endif

#define Alc_NEW_(alc, T, n, zero) \
	Alc_invoke(alc, AlcReq_new(sizeof(T) * (n), _Alignof(T), zero), nullptr, nullptr)

#define Alc_NEW(alc, T) \
	Alc_NEW_(alc, T, 1, Alc_ZERO)

#define Alc_NEW(alc, T) \
	Alc_NEW_(alc, T, 1, Alc_ZERO)
