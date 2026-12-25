// Numbers as text and back through the streams of the standard library.
// File name: inferred (0x496b60, 0x49c3d0 and 0x49d6c0 expand the same few lines).
#ifndef STRINGSTREAM_H
#define STRINGSTREAM_H

#include "GameString.h"
#include <sstream>

// The parts of the VC 7.1 stream library that these helpers bring into the game code, 0x48bb30..0x4a0180. Library source, not ours
// INSTANCE: FLATOUT 0x0048bb30 ??5?$basic_istream@DU?$char_traits@D@std@@@std@@QAEAAV01@AA_K@Z
// INSTANCE: FLATOUT 0x0048bcd0 ?overflow@?$basic_stringbuf@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@MAEHH@Z
// INSTANCE: FLATOUT 0x0048bec0 ?pbackfail@?$basic_stringbuf@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@MAEHH@Z
// INSTANCE: FLATOUT 0x0048bf20 ?underflow@?$basic_stringbuf@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@MAEHXZ
// INSTANCE: FLATOUT 0x0048bf80 ?seekoff@?$basic_stringbuf@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@MAE?AV?$fpos@H@2@JHH@Z
// INSTANCE: FLATOUT 0x0048c100 ?seekpos@?$basic_stringbuf@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@MAE?AV?$fpos@H@2@V32@H@Z
// INSTANCE: FLATOUT 0x0048c1e0 ??0?$basic_istringstream@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@1@H@Z
// INSTANCE: FLATOUT 0x0048c310 ??0?$basic_stringbuf@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@1@H@Z
// INSTANCE: FLATOUT 0x0048c280 ??_G?$basic_stringbuf@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0048c2b0 ??_G?$basic_istringstream@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0048c3a0 ?_Tidy@?$basic_stringbuf@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@IAEXXZ
// INSTANCE: FLATOUT 0x0048c420 ?get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@QBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAA_K@Z
// INSTANCE: FLATOUT 0x0048c450 ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAA_N@Z
// INSTANCE: FLATOUT 0x0048c700 ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAAG@Z
// INSTANCE: FLATOUT 0x0048c850 ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAAI@Z
// INSTANCE: FLATOUT 0x0048c9a0 ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAAJ@Z
// INSTANCE: FLATOUT 0x0048cad0 ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAAK@Z
// INSTANCE: FLATOUT 0x0048cc00 ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAA_J@Z
// INSTANCE: FLATOUT 0x0048cd30 ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAA_K@Z
// INSTANCE: FLATOUT 0x0048ce60 ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAAM@Z
// INSTANCE: FLATOUT 0x0048cfa0 ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAAN@Z
// INSTANCE: FLATOUT 0x0048d0f0 ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAAO@Z
// INSTANCE: FLATOUT 0x0048d240 ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAAPAX@Z
// INSTANCE: FLATOUT 0x0048d380 ?_Init@?$basic_stringbuf@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@IAEXPBDIH@Z
// INSTANCE: FLATOUT 0x0048d440 ?_Getifld@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@ABAHPADAAV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@1HABVlocale@2@@Z
// INSTANCE: FLATOUT 0x0048d950 ?_Getffld@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@ABAHPADAAV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@1ABVlocale@2@@Z
// INSTANCE: FLATOUT 0x0048e8a0 ?do_grouping@?$numpunct@D@std@@MBE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@2@XZ
// INSTANCE: FLATOUT 0x0048e8e0 ?do_falsename@?$numpunct@D@std@@MBE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@2@XZ
// INSTANCE: FLATOUT 0x0048e920 ?do_truename@?$numpunct@D@std@@MBE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@2@XZ
// INSTANCE: FLATOUT 0x0048e960 ??_G?$numpunct@D@std@@MAEPAXI@Z
// INSTANCE: FLATOUT 0x0048e9b0 ?append@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ID@Z
// INSTANCE: FLATOUT 0x0048ea80 ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ID@Z
// INSTANCE: FLATOUT 0x0048eb30 ?widen@?$basic_ios@DU?$char_traits@D@std@@@std@@QBEDD@Z
// INSTANCE: FLATOUT 0x0048ebd0 ?append@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ABV12@II@Z
// INSTANCE: FLATOUT 0x0048ecc0 ?_Inc@?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@AAEXXZ
// INSTANCE: FLATOUT 0x0048ed10 ?_Peek@?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@AAEDXZ
// INSTANCE: FLATOUT 0x0048ed60 ??$use_facet@V?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@@std@@YAABV?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@0@ABVlocale@0@@Z
// INSTANCE: FLATOUT 0x0048ee20 ??$use_facet@V?$numpunct@D@std@@@std@@YAABV?$numpunct@D@0@ABVlocale@0@@Z
// INSTANCE: FLATOUT 0x0048eee0 ??$_Getloctxt@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@YAHAAV?$istreambuf_iterator@DU?$char_traits@D@std@@@0@0IPBD@Z
// INSTANCE: FLATOUT 0x0048f260 ??$?9DU?$char_traits@D@std@@@std@@YA_NABV?$istreambuf_iterator@DU?$char_traits@D@std@@@0@0@Z
// INSTANCE: FLATOUT 0x0048f260 ??D?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@QBEDXZ
// INSTANCE: FLATOUT 0x0048f2b0 ??0?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@QAE@I@Z
// INSTANCE: FLATOUT 0x0048f2f0 ??0?$numpunct@D@std@@QAE@I@Z
// INSTANCE: FLATOUT 0x0048f320 ?_Init@?$numpunct@D@std@@IAEXABV_Locinfo@2@@Z
// INSTANCE: FLATOUT 0x0048f400 ??$_Maklocstr@D@std@@YAPADPBDPADABU_Cvtvec@@@Z
// INSTANCE: FLATOUT 0x0048f440 ?setbuf@?$basic_streambuf@DU?$char_traits@D@std@@@std@@MAEPAV12@PADH@Z
// INSTANCE: FLATOUT 0x0048f450 ?xsputn@?$basic_streambuf@DU?$char_traits@D@std@@@std@@MAEHPBDH@Z
// INSTANCE: FLATOUT 0x0048f500 ?xsgetn@?$basic_streambuf@DU?$char_traits@D@std@@@std@@MAEHPADH@Z
// INSTANCE: FLATOUT 0x0048f5a0 ?uflow@?$basic_streambuf@DU?$char_traits@D@std@@@std@@MAEHXZ
// INSTANCE: FLATOUT 0x0048f5d0 ??_Gfacet@locale@std@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0048f5f0 ?_Incref@facet@locale@std@@QAEXXZ
// INSTANCE: FLATOUT 0x0048f620 ?sgetc@?$basic_streambuf@DU?$char_traits@D@std@@@std@@QAEHXZ
// INSTANCE: FLATOUT 0x0048f650 ??$use_facet@V?$ctype@D@std@@@std@@YAABV?$ctype@D@0@ABVlocale@0@@Z
// INSTANCE: FLATOUT 0x0048f720 ?_Getcat@?$ctype@D@std@@SAIPAPBVfacet@locale@2@@Z
// INSTANCE: FLATOUT 0x0048f7b0 ??_G?$ctype@D@std@@MAEPAXI@Z
// INSTANCE: FLATOUT 0x0048f7f0 ?do_tolower@?$ctype@D@std@@MBEPBDPADPBD@Z
// INSTANCE: FLATOUT 0x0048f820 ?do_tolower@?$ctype@D@std@@MBEDD@Z
// INSTANCE: FLATOUT 0x0048f840 ?do_toupper@?$ctype@D@std@@MBEPBDPADPBD@Z
// INSTANCE: FLATOUT 0x0048f870 ?do_toupper@?$ctype@D@std@@MBEDD@Z
// INSTANCE: FLATOUT 0x0048f890 ?do_widen@?$ctype@D@std@@MBEPBDPBD0PAD@Z
// INSTANCE: FLATOUT 0x0048f8c0 ?do_widen@?$ctype@D@std@@MBEDD@Z
// INSTANCE: FLATOUT 0x0048f8d0 ?do_narrow@?$ctype@D@std@@MBEPBDPBD0DPAD@Z
// INSTANCE: FLATOUT 0x0048f900 ?do_narrow@?$ctype@D@std@@MBEDDD@Z
// INSTANCE: FLATOUT 0x0048f910 ??_G?$basic_streambuf@DU?$char_traits@D@std@@@std@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0048f930 ?overflow@?$basic_streambuf@DU?$char_traits@D@std@@@std@@MAEHH@Z
// INSTANCE: FLATOUT 0x0048f940 ?underflow@?$basic_streambuf@DU?$char_traits@D@std@@@std@@MAEHXZ
// INSTANCE: FLATOUT 0x0048f950 ?seekoff@?$basic_streambuf@DU?$char_traits@D@std@@@std@@MAE?AV?$fpos@H@2@JHH@Z
// INSTANCE: FLATOUT 0x0048f990 ??_G?$basic_istream@DU?$char_traits@D@std@@@std@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0048f9d0 ??_G?$basic_ios@DU?$char_traits@D@std@@@std@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0048fa00 ??_Gios_base@std@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0048fa20 ??1?$basic_streambuf@DU?$char_traits@D@std@@@std@@UAE@XZ
// INSTANCE: FLATOUT 0x0048fa90 ?_Ipfx@?$basic_istream@DU?$char_traits@D@std@@@std@@QAE_N_N@Z
// INSTANCE: FLATOUT 0x0048fbf0 ?snextc@?$basic_streambuf@DU?$char_traits@D@std@@@std@@QAEHXZ
// INSTANCE: FLATOUT 0x0048fc50 ?setstate@?$basic_ios@DU?$char_traits@D@std@@@std@@QAEXH_N@Z
// INSTANCE: FLATOUT 0x0048fc80 ??1locale@std@@QAE@XZ
// INSTANCE: FLATOUT 0x0048fcd0 ?_Decref@facet@locale@std@@QAEPAV123@XZ
// INSTANCE: FLATOUT 0x0048fd10 ?getloc@ios_base@std@@QBE?AVlocale@2@XZ
// INSTANCE: FLATOUT 0x0049a330 ??6?$basic_ostream@DU?$char_traits@D@std@@@std@@QAEAAV01@_K@Z
// INSTANCE: FLATOUT 0x0049a730 ?put@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@QBE?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@D_K@Z
// INSTANCE: FLATOUT 0x0048f980 ??1facet@locale@std@@UAE@XZ
// INSTANCE: FLATOUT 0x0049a4f0 ??0?$basic_ostringstream@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAE@H@Z
// INSTANCE: FLATOUT 0x0049a5e0 ??0?$basic_stringbuf@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAE@H@Z
// INSTANCE: FLATOUT 0x0049a580 ??_G?$basic_ostringstream@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0049a650 ?str@?$basic_stringbuf@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QBE?AV?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@2@XZ
// INSTANCE: FLATOUT 0x0049a760 ?do_put@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@D_N@Z
// INSTANCE: FLATOUT 0x0049a940 ?do_put@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@DJ@Z
// INSTANCE: FLATOUT 0x0049a9a0 ?do_put@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@DK@Z
// INSTANCE: FLATOUT 0x0049aa00 ?do_put@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@D_J@Z
// INSTANCE: FLATOUT 0x0049aa70 ?do_put@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@D_K@Z
// INSTANCE: FLATOUT 0x0049aae0 ?do_put@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@DN@Z
// INSTANCE: FLATOUT 0x0049ac80 ?do_put@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@DO@Z
// INSTANCE: FLATOUT 0x0049ae20 ?do_put@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@DPBX@Z
// INSTANCE: FLATOUT 0x0049ae70 ??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// INSTANCE: FLATOUT 0x0049ae90 ?_Fput@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@ABA?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@DPBDIIII@Z
// INSTANCE: FLATOUT 0x0049b3e0 ?_Ifmt@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@ABAPADPADPBDH@Z
// INSTANCE: FLATOUT 0x0049b460 ?_Iput@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@ABA?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@DPADI@Z
// INSTANCE: FLATOUT 0x0049b6c0 ?_Putc@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@ABA?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@PBDI@Z
// INSTANCE: FLATOUT 0x0049b740 ?_Rep@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@ABA?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@DI@Z
// INSTANCE: FLATOUT 0x0049b7b0 ?append@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z
// INSTANCE: FLATOUT 0x0049b8b0 ?insert@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@IID@Z
// INSTANCE: FLATOUT 0x0049b9c0 ?_Putgrouped@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@ABA?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@PBDID@Z
// INSTANCE: FLATOUT 0x0049ba60 ??$use_facet@V?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@@std@@YAABV?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@0@ABVlocale@0@@Z
// INSTANCE: FLATOUT 0x0049bb20 ??0?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@QAE@I@Z
// INSTANCE: FLATOUT 0x0049bb70 ??_G?$basic_ostream@DU?$char_traits@D@std@@@std@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0049bbb0 ??0sentry@?$basic_ostream@DU?$char_traits@D@std@@@std@@QAE@AAV12@@Z
// INSTANCE: FLATOUT 0x0049bbb0 ??0sentry@?$basic_ostream@GU?$char_traits@G@std@@@std@@QAE@AAV12@@Z
// INSTANCE: FLATOUT 0x0049c660 ??5?$basic_istream@DU?$char_traits@D@std@@@std@@QAEAAV01@AA_J@Z
// INSTANCE: FLATOUT 0x0049c800 ?get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@QBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAA_J@Z
// INSTANCE: FLATOUT 0x0049d890 ??6?$basic_ostream@GU?$char_traits@G@std@@@std@@QAEAAV01@_J@Z
// INSTANCE: FLATOUT 0x0049da50 ??0?$basic_ostringstream@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@QAE@H@Z
// INSTANCE: FLATOUT 0x0049e0b0 ??0?$basic_stringbuf@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@QAE@H@Z
// INSTANCE: FLATOUT 0x0049dae0 ?overflow@?$basic_stringbuf@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@MAEGG@Z
// INSTANCE: FLATOUT 0x0049dce0 ?pbackfail@?$basic_stringbuf@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@MAEGG@Z
// INSTANCE: FLATOUT 0x0049dd40 ?underflow@?$basic_stringbuf@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@MAEGXZ
// INSTANCE: FLATOUT 0x0049dda0 ?seekoff@?$basic_stringbuf@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@MAE?AV?$fpos@H@2@JHH@Z
// INSTANCE: FLATOUT 0x0049df30 ?seekpos@?$basic_stringbuf@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@MAE?AV?$fpos@H@2@V32@H@Z
// INSTANCE: FLATOUT 0x0049e020 ??_G?$basic_ostringstream@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0049e080 ??_G?$basic_stringbuf@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0049e120 ?str@?$basic_stringbuf@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@QBE?AV?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@2@XZ
// INSTANCE: FLATOUT 0x0049e210 ?_Tidy@?$basic_stringbuf@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@IAEXXZ
// INSTANCE: FLATOUT 0x0049e2a0 ?put@?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@QBE?AV?$ostreambuf_iterator@GU?$char_traits@G@std@@@2@V32@AAVios_base@2@G_J@Z
// INSTANCE: FLATOUT 0x0049e2d0 ?do_put@?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@GU?$char_traits@G@std@@@2@V32@AAVios_base@2@G_N@Z
// INSTANCE: FLATOUT 0x0049e4b0 ?do_put@?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@GU?$char_traits@G@std@@@2@V32@AAVios_base@2@GJ@Z
// INSTANCE: FLATOUT 0x0049e510 ?do_put@?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@GU?$char_traits@G@std@@@2@V32@AAVios_base@2@GK@Z
// INSTANCE: FLATOUT 0x0049e570 ?do_put@?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@GU?$char_traits@G@std@@@2@V32@AAVios_base@2@G_J@Z
// INSTANCE: FLATOUT 0x0049e5e0 ?do_put@?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@GU?$char_traits@G@std@@@2@V32@AAVios_base@2@G_K@Z
// INSTANCE: FLATOUT 0x0049e650 ?do_put@?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@GU?$char_traits@G@std@@@2@V32@AAVios_base@2@GN@Z
// INSTANCE: FLATOUT 0x0049e7f0 ?do_put@?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@GU?$char_traits@G@std@@@2@V32@AAVios_base@2@GO@Z
// INSTANCE: FLATOUT 0x0049e990 ?do_put@?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@GU?$char_traits@G@std@@@2@V32@AAVios_base@2@GPBX@Z
// INSTANCE: FLATOUT 0x0049e9e0 ?_Fput@?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@ABA?AV?$ostreambuf_iterator@GU?$char_traits@G@std@@@2@V32@AAVios_base@2@GPBDIIII@Z
// INSTANCE: FLATOUT 0x0049ef80 ?_Iput@?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@ABA?AV?$ostreambuf_iterator@GU?$char_traits@G@std@@@2@V32@AAVios_base@2@GPADI@Z
// INSTANCE: FLATOUT 0x0049f1f0 ?_Put@?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@ABA?AV?$ostreambuf_iterator@GU?$char_traits@G@std@@@2@V32@PBGI@Z
// INSTANCE: FLATOUT 0x0049f270 ?_Rep@?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@ABA?AV?$ostreambuf_iterator@GU?$char_traits@G@std@@@2@V32@GI@Z
// INSTANCE: FLATOUT 0x0049f2e0 ?do_decimal_point@?$numpunct@G@std@@MBEGXZ
// INSTANCE: FLATOUT 0x0049f2f0 ?do_thousands_sep@?$numpunct@G@std@@MBEGXZ
// INSTANCE: FLATOUT 0x0049f300 ?do_falsename@?$numpunct@G@std@@MBE?AV?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@2@XZ
// INSTANCE: FLATOUT 0x0049f340 ?do_truename@?$numpunct@G@std@@MBE?AV?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@2@XZ
// INSTANCE: FLATOUT 0x0049f380 ??_G?$numpunct@G@std@@MAEPAXI@Z
// INSTANCE: FLATOUT 0x0049f3d0 ?widen@?$basic_ios@GU?$char_traits@G@std@@@std@@QBEGD@Z
// INSTANCE: FLATOUT 0x0049f470 ?_Init@?$basic_streambuf@DU?$char_traits@D@std@@@std@@IAEXXZ
// INSTANCE: FLATOUT 0x0049f470 ?_Init@?$basic_streambuf@GU?$char_traits@G@std@@@std@@IAEXXZ
// INSTANCE: FLATOUT 0x0049f4d0 ?_Putc@?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@ABA?AV?$ostreambuf_iterator@GU?$char_traits@G@std@@@2@V32@PBDI@Z
// INSTANCE: FLATOUT 0x0049f590 ?_Putgrouped@?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@ABA?AV?$ostreambuf_iterator@GU?$char_traits@G@std@@@2@V32@PBDIG@Z
// INSTANCE: FLATOUT 0x0049f630 ?_Tidy@?$numpunct@D@std@@AAEXXZ
// INSTANCE: FLATOUT 0x0049f630 ?_Tidy@?$numpunct@G@std@@AAEXXZ
// INSTANCE: FLATOUT 0x0049f650 ??$use_facet@V?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@@std@@YAABV?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@0@ABVlocale@0@@Z
// INSTANCE: FLATOUT 0x0049f710 ??$use_facet@V?$numpunct@G@std@@@std@@YAABV?$numpunct@G@0@ABVlocale@0@@Z
// INSTANCE: FLATOUT 0x0049f7d0 ??0?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@QAE@I@Z
// INSTANCE: FLATOUT 0x0049f810 ??0?$numpunct@G@std@@QAE@I@Z
// INSTANCE: FLATOUT 0x0049f840 ?_Init@?$numpunct@G@std@@IAEXABV_Locinfo@2@@Z
// INSTANCE: FLATOUT 0x0049f980 ?xsputn@?$basic_streambuf@GU?$char_traits@G@std@@@std@@MAEHPBGH@Z
// INSTANCE: FLATOUT 0x0049fa40 ?xsgetn@?$basic_streambuf@GU?$char_traits@G@std@@@std@@MAEHPAGH@Z
// INSTANCE: FLATOUT 0x0049fb00 ?uflow@?$basic_streambuf@GU?$char_traits@G@std@@@std@@MAEGXZ
// INSTANCE: FLATOUT 0x0049fb30 ??$_Maklocstr@G@std@@YAPAGPBDPAGABU_Cvtvec@@@Z
// INSTANCE: FLATOUT 0x0049fbe0 ??$use_facet@V?$ctype@G@std@@@std@@YAABV?$ctype@G@0@ABVlocale@0@@Z
// INSTANCE: FLATOUT 0x0049fca0 ??0?$ctype@G@std@@QAE@I@Z
// INSTANCE: FLATOUT 0x0049fd00 ??_G?$ctype@G@std@@MAEPAXI@Z
// INSTANCE: FLATOUT 0x0049fd40 ?do_is@?$ctype@G@std@@MBEPBGPBG0PAF@Z
// INSTANCE: FLATOUT 0x0049fd60 ?do_is@?$ctype@G@std@@MBE_NFG@Z
// INSTANCE: FLATOUT 0x0049fd90 ?do_scan_is@?$ctype@G@std@@MBEPBGFPBG0@Z
// INSTANCE: FLATOUT 0x0049fdd0 ?do_scan_not@?$ctype@G@std@@MBEPBGFPBG0@Z
// INSTANCE: FLATOUT 0x0049fe10 ?do_tolower@?$ctype@G@std@@MBEPBGPAGPBG@Z
// INSTANCE: FLATOUT 0x0049fe50 ?do_tolower@?$ctype@G@std@@MBEGG@Z
// INSTANCE: FLATOUT 0x0049fe70 ?do_toupper@?$ctype@G@std@@MBEPBGPAGPBG@Z
// INSTANCE: FLATOUT 0x0049feb0 ?do_toupper@?$ctype@G@std@@MBEGG@Z
// INSTANCE: FLATOUT 0x0049fed0 ?do_widen@?$ctype@G@std@@MBEPBDPBD0PAG@Z
// INSTANCE: FLATOUT 0x0049ff30 ?do_widen@?$ctype@G@std@@MBEGD@Z
// INSTANCE: FLATOUT 0x0049ff80 ?do_narrow@?$ctype@G@std@@MBEPBGPBG0DPAD@Z
// INSTANCE: FLATOUT 0x0049fff0 ?do_narrow@?$ctype@G@std@@MBEDGD@Z
// INSTANCE: FLATOUT 0x004a0030 ??_G?$basic_streambuf@GU?$char_traits@G@std@@@std@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004a0050 ?overflow@?$basic_streambuf@GU?$char_traits@G@std@@@std@@MAEGG@Z
// INSTANCE: FLATOUT 0x004a0060 ?underflow@?$basic_streambuf@GU?$char_traits@G@std@@@std@@MAEGXZ
// INSTANCE: FLATOUT 0x004a0070 ?seekpos@?$basic_streambuf@DU?$char_traits@D@std@@@std@@MAE?AV?$fpos@H@2@V32@H@Z
// INSTANCE: FLATOUT 0x004a00a0 ??_G?$basic_ios@GU?$char_traits@G@std@@@std@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004a00d0 ??_G?$basic_ostream@GU?$char_traits@G@std@@@std@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004a0110 ??1?$basic_streambuf@GU?$char_traits@G@std@@@std@@UAE@XZ
// INSTANCE: FLATOUT 0x004a0180 ?flush@?$basic_ostream@DU?$char_traits@D@std@@@std@@QAEAAV12@XZ
// INSTANCE: FLATOUT 0x004a0180 ?flush@?$basic_ostream@GU?$char_traits@G@std@@@std@@QAEAAV12@XZ
// INSTANCE: FLATOUT 0x0066319c ??_7?$basic_istream@DU?$char_traits@D@std@@@std@@6B@
// INSTANCE: FLATOUT 0x006631a0 ??_7?$basic_streambuf@DU?$char_traits@D@std@@@std@@6B@
// INSTANCE: FLATOUT 0x006631d4 ??_7?$basic_ios@DU?$char_traits@D@std@@@std@@6B@
// INSTANCE: FLATOUT 0x006631d8 ??_7?$ctype@D@std@@6B@
// INSTANCE: FLATOUT 0x0066321c ??_7?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@6B@
// INSTANCE: FLATOUT 0x0066324c ??_7?$numpunct@D@std@@6B@
// INSTANCE: FLATOUT 0x00663264 ??_7?$basic_stringbuf@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@6B@
// INSTANCE: FLATOUT 0x006632a0 ??_7?$basic_istringstream@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@6B@
// INSTANCE: FLATOUT 0x00663720 ??_7?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@6B@
// INSTANCE: FLATOUT 0x00663c20 ??_7?$basic_streambuf@GU?$char_traits@G@std@@@std@@6B@
// INSTANCE: FLATOUT 0x00663c58 ??_7?$ctype@G@std@@6B@
// INSTANCE: FLATOUT 0x00663ca8 ??_7?$numpunct@G@std@@6B@
// INSTANCE: FLATOUT 0x00663cc0 ??_7?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@6B@
// INSTANCE: FLATOUT 0x00663ce4 ??_7?$basic_stringbuf@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@6B@
// INSTANCE: FLATOUT 0x006c5434 ?_Stz@?$fpos@H@std@@0HA
// INSTANCE: FLATOUT 0x00632e74 ?_BADOFF@std@@3JB
// Parts of the libraries that the functions above use
// INSTANCE: FLATOUT 0x00521c31 ??0_Mutex@std@@QAE@XZ
// INSTANCE: FLATOUT 0x0052205a ??0locale@std@@QAE@XZ
// INSTANCE: FLATOUT 0x00521c49 ??1_Mutex@std@@QAE@XZ
// INSTANCE: FLATOUT 0x00521c5e ?_Lock@_Mutex@std@@QAEXXZ
// INSTANCE: FLATOUT 0x00521c67 ?_Unlock@_Mutex@std@@QAEXXZ
// INSTANCE: FLATOUT 0x0052292e __Mtxinit
// INSTANCE: FLATOUT 0x00522939 __Mtxdst
// INSTANCE: FLATOUT 0x00522944 __Mtxlock
// INSTANCE: FLATOUT 0x0052294f __Mtxunlock
// INSTANCE: FLATOUT 0x005e689d ??1bad_cast@@UAE@XZ
// INSTANCE: FLATOUT 0x005e7bea __errno
// INSTANCE: FLATOUT 0x005e7e2e _strtol
// INSTANCE: FLATOUT 0x005e80bc __strtoi64
// INSTANCE: FLATOUT 0x005e80d3 __strtoui64
// INSTANCE: FLATOUT 0x005e80ea _localeconv
// INSTANCE: FLATOUT 0x0064f750 ??_7bad_cast@@6B@
// INSTANCE: FLATOUT 0x0066374c ??_7?$basic_ostringstream@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@6B@
// INSTANCE: FLATOUT 0x00663c94 ??_7?$basic_ostringstream@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@6B@
// INSTANCE: FLATOUT 0x006793dc ___lconv
// INSTANCE: FLATOUT 0x00695f80 ?_Fpz@std@@3_JA
// INSTANCE: FLATOUT 0x00695fcc ?_Id_cnt@id@locale@std@@0HA
// INSTANCE: FLATOUT 0x00695fd4 ?id@?$ctype@D@std@@2V0locale@2@A
// INSTANCE: FLATOUT 0x00695fdc ?id@?$ctype@G@std@@2V0locale@2@A
// INSTANCE: FLATOUT 0x006c5268 ?_Psave@?$_Facetptr@V?$numpunct@D@std@@@std@@2PBVfacet@locale@2@B
// INSTANCE: FLATOUT 0x006c526c ?_Psave@?$_Facetptr@V?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@@std@@2PBVfacet@locale@2@B
// INSTANCE: FLATOUT 0x006c5270 ?_Psave@?$_Facetptr@V?$ctype@D@std@@@std@@2PBVfacet@locale@2@B
// INSTANCE: FLATOUT 0x006c527c ?_Psave@?$_Facetptr@V?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@@std@@2PBVfacet@locale@2@B
// INSTANCE: FLATOUT 0x006c5280 ?_Psave@?$_Facetptr@V?$numpunct@G@std@@@std@@2PBVfacet@locale@2@B
// INSTANCE: FLATOUT 0x006c5284 ?_Psave@?$_Facetptr@V?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@@std@@2PBVfacet@locale@2@B
// INSTANCE: FLATOUT 0x006c5288 ?_Psave@?$_Facetptr@V?$ctype@G@std@@@std@@2PBVfacet@locale@2@B
// INSTANCE: FLATOUT 0x006c60cc ?id@?$numpunct@D@std@@2V0locale@2@A
// INSTANCE: FLATOUT 0x006c60d0 ?id@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@2V0locale@2@A
// INSTANCE: FLATOUT 0x006c60d4 ?id@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@2V0locale@2@A
// INSTANCE: FLATOUT 0x006c60d8 ?id@?$numpunct@G@std@@2V0locale@2@A
// INSTANCE: FLATOUT 0x006c60dc ?id@?$num_put@GV?$ostreambuf_iterator@GU?$char_traits@G@std@@@std@@@std@@2V0locale@2@A

// name: inferred - numbers as text through a stream, inlined in 0x496b60, 0x49d6c0 and 0x49c3d0
template <class T> inline String ToString(const T &value)
{
	std::basic_ostringstream<char, std::char_traits<char>, HeapAllocator<char> > stream;
	stream << value;
	return stream.str();
}

template <class T> inline WideString ToWideString(const T &value)
{
	std::basic_ostringstream<wchar_t, std::char_traits<wchar_t>, HeapAllocator<wchar_t> > stream;
	stream << value;
	return stream.str();
}

// name: inferred - a text as a number
// evidence: 0x0048b920 and 0x0049c3d0 expand it, there is no copy of its own that is called. Only likely: a plain form that matches replaces it
template <class T>
__forceinline T FromString(const String &text)
{
	T value;
	std::basic_istringstream<char, std::char_traits<char>, HeapAllocator<char> > stream(text);
	stream >> value;
	return value;
}

#endif
