#ifndef Arc_SAFE
	#define Arc_SAFE LIBSILVER_SAFE
#endif

typedef struct {
	union {
		_Alignas(1ull << RcClass_width) char align__;
		_Atomic u32_lf count;
	};
} ArcState;

typedef struct {
	union {
		Ptr value;
		usize raw_value;
	};
} Arc;

constexpr Arc ConstArc = { .raw_value = RcClass_Const };

Arc Arc_from(ArcState *state, RcClass class) {
	#if Arc_SAFE
		ASSERT(
			!((usize)state & Rc_classmask)
			, "state not aligned"
		);
		ASSERT(class <= ENUM_MAX(RcClass));
	#endif

	return (Arc) {
		.raw_value = ((usize)state & Rc_ptrmask) | (usize)class
	};
}

Arc Arc_uniquefrom(Ptr data) {
	return Arc_from(data, RcClass_Unique);
}

Arc Arc_constfrom(Ptr data) {
	return Arc_from(data, RcClass_Const);
}

#define CONSTEXPR_Arc_constfrom CONSTEXPR_Rc_constfrom
#define CONSTEXPR_Arc_uniquefrom CONSTEXPR_Rc_uniquefrom

ArcState *Arc_state(Arc this) {
	return (Ptr)(this.raw_value & Rc_ptrmask);
}

RcClass Arc_class(Arc this) {
	auto const class = (RcClass)(this.raw_value & Rc_classmask);
	#if Arc_SAFE
		ASSERT(class <= ENUM_MAX(RcClass));
	#endif

	return class;
}

Arc Arc_init(ArcState *state) {
	state->count = 1;
	return Arc_from(state, RcClass_Owner);
}

bool Arc_release(Arc this) {
	switch (Arc_class(this)) {
		case RcClass_Const:
		case RcClass_Weak:
			return false;

		case RcClass_Unique:
			return true;

		case RcClass_Owner:
			auto const state = Arc_state(this);
			return atom_sub(&state->count, 1, atom_sync) == 1;

		default:
			UNREACHABLE(false);
	}
}

Arc Arc_copy(Arc this) {
	switch (Arc_class(this)) {
		case RcClass_Const:
			return this;

		case RcClass_Unique:
			return Arc_from(Arc_state(this), RcClass_Const);

		case RcClass_Weak:
		case RcClass_Owner: {
			auto const state = Arc_state(this);
			atom_add(&state->count, 1, atom_sync);
			return Arc_from(state, RcClass_Owner);
		}

		default:
			UNREACHABLE(false);
	}
}

Arc Arc_weak(Arc this) {
	switch (Arc_class(this)) {
		case RcClass_Const:
		case RcClass_Weak:
			return this;

		case RcClass_Unique:
			return Arc_from(Arc_state(this), RcClass_Const);

		case RcClass_Owner:
			return Arc_from(Arc_state(this), RcClass_Weak);

		default:
			UNREACHABLE(false);
	}
}

Arc Arc_const(Arc this) {
	switch (Arc_class(this)) {
		case RcClass_Const:
			return this;

		case RcClass_Weak:
		case RcClass_Owner:
		case RcClass_Unique:
			return Arc_from(Arc_state(this), RcClass_Const);

		default:
			UNREACHABLE(false);
	}
}
