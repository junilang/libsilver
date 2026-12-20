typedef struct {
	uword pagesz;
	uword alcgranularity;
} nt_envinfo;

nt_envinfo global_nt_envinfo_ = {};

[[gnu::constructor(101)]]
void nt_setup_envinfo_ctor_() {
	SYSTEM_INFO info;
	GetSystemInfo(&info);

	global_nt_envinfo_.alcgranularity = info.dwAllocationGranularity;
	global_nt_envinfo_.pagesz = info.dwPageSize;
}
