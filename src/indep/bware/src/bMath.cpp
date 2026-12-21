#include "../../libs/support/utility/UMath.h"
#include <cmath>
#include "bMath.hpp"
#include <math.h>

// Candidate C++ bodies transcribed from the supplied PC EXE.
// No compiled byte match is claimed; see the external evidence manifest.
unsigned int bDefaultSeed = 0x12345678u;

// PC 0x0045D860; bEndianSwap64__FPv
void bEndianSwap64(void* value)
{
    const long long bits = *static_cast<const long long*>(value);
    unsigned char* bytes = static_cast<unsigned char*>(value);
    bytes[7] = static_cast<unsigned char>(bits);
    bytes[6] = static_cast<unsigned char>(bits >> 8);
    bytes[5] = static_cast<unsigned char>(bits >> 16);
    bytes[4] = static_cast<unsigned char>(bits >> 24);
    bytes[3] = static_cast<unsigned char>(bits >> 32);
    bytes[2] = static_cast<unsigned char>(bits >> 40);
    bytes[1] = static_cast<unsigned char>(bits >> 48);
    bytes[0] = static_cast<unsigned char>(bits >> 56);
}

// PC 0x0045D8D0; bEndianSwap32__FPv
void bEndianSwap32(void* value)
{
    const unsigned int bits = *static_cast<const unsigned int*>(value);
    unsigned char* bytes = static_cast<unsigned char*>(value);
    bytes[2] = static_cast<unsigned char>(bits >> 8);
    bytes[3] = static_cast<unsigned char>(bits);
    bytes[1] = static_cast<unsigned char>(bits >> 16);
    bytes[0] = static_cast<unsigned char>(bits >> 24);
}

// PC 0x0045D8F0; bEndianSwap16__FPv
void bEndianSwap16(void* value)
{
    const unsigned short bits = *static_cast<const unsigned short*>(value);
    unsigned char* bytes = static_cast<unsigned char*>(value);
    bytes[1] = static_cast<unsigned char>(bits);
    bytes[0] = static_cast<unsigned char>(bits >> 8);
}

// PC 0x0045D900; bInverse__Fi
int bInverse(int a)
{
    if (a == 0) return 0x7fffffff;
    return static_cast<int>(static_cast<unsigned int>(0x7fffffff / a) << 1);
}

// PC 0x0045D920; bDiv__Fii
int bDiv(int a, int b)
{
    if (b == 0) {
        if (a == 0) return 0;
        return a > 0 ? 0x7fffffff : static_cast<int>(0x80000000u);
    }
    const long long product = static_cast<long long>(0x7fffffff / b) * a;
    return static_cast<int>(static_cast<unsigned int>(product >> 16) << 1);
}

// PC 0x0045D960; bSqrt32__FUi
unsigned int bSqrt32(unsigned int a)
{
    unsigned int root = 0;
    unsigned int remainder = 0;
    int count = 16;
    do {
        remainder = (remainder << 2) + (a >> 30);
        root += root;
        if (root < remainder) {
            remainder -= root + 1;
            root += 2;
        }
        a <<= 2;
    } while (--count != 0);
    return root >> 1;
}

// PC 0x00462890; bSetRandomSeed__FUiPUi
void bSetRandomSeed(unsigned int seed, unsigned int* state)
{
    const unsigned int mixed = seed ^ 0x1d872b41u;
    const unsigned int shifted = (mixed >> 5) ^ mixed;
    *state = (shifted << 27) ^ shifted ^ mixed;
}

// PC 0x0045D9A0; bRandom__FiPUi
unsigned int bRandom(int range, unsigned int* state)
{
    if (range == 0) return 0;
    const unsigned int result = *state % static_cast<unsigned int>(range);
    const unsigned int mixed = *state ^ 0x1d872b41u;
    const unsigned int shifted = (mixed >> 5) ^ mixed;
    *state = (shifted << 27) ^ shifted ^ mixed;
    return result;
}

// PC 0x0045DA30; bRandom__Fi
unsigned int bRandom(int range)
{
    if (range == 0) return 0;
    const unsigned int result = bDefaultSeed % static_cast<unsigned int>(range);
    const unsigned int mixed = bDefaultSeed ^ 0x1d872b41u;
    const unsigned int shifted = (mixed >> 5) ^ mixed;
    bDefaultSeed = (shifted << 27) ^ shifted ^ mixed;
    return result;
}

// PC 0x0045DB00; bSignedMod__Fii
int bSignedMod(int a, int b)
{
    const int width = b < 0 ? static_cast<int>(0u - static_cast<unsigned int>(b)) : b;
    const int quotient = a / width;
    unsigned int product = static_cast<unsigned int>(quotient) * static_cast<unsigned int>(width);
    if (a < 0) product -= static_cast<unsigned int>(width);
    return static_cast<int>(static_cast<unsigned int>(a) - product);
}

// PC 0x0045DBD0; bSin__Ff. Original dependency: bSin(unsigned short).
float bSin(float angle)
{
    return bSin(static_cast<unsigned short>(static_cast<long long>(angle * 10430.3779296875f)));
}

// PC 0x0045DBF0; bCos__FUs. Original dependency: bSin(unsigned short).
float bCos(unsigned short angle)
{
    return bSin(static_cast<unsigned short>(angle + 0x4000));
}

// Original PC data. Entry names come from debug; offsets come from x86 accesses.
struct ASinTableEntry { unsigned short Angle; float Slope; };
ASinTableEntry bASinTable[209] = {
    { 0, 0.15919999778270721435546875f },
    { 326, 0.1592999994754791259765625f },
    { 652, 0.15960000455379486083984375f },
    { 979, 0.16009999811649322509765625f },
    { 1307, 0.16079999506473541259765625f },
    { 1636, 0.16159999370574951171875f },
    { 1967, 0.1624999940395355224609375f },
    { 2300, 0.16369999945163726806640625f },
    { 2635, 0.16509999334812164306640625f },
    { 2973, 0.16670000553131103515625f },
    { 3315, 0.168500006198883056640625f },
    { 3660, 0.17049999535083770751953125f },
    { 4009, 0.17290000617504119873046875f },
    { 4363, 0.17560000717639923095703125f },
    { 4723, 0.178499996662139892578125f },
    { 5088, 0.1818999946117401123046875f },
    { 5461, 0.1847999989986419677734375f },
    { 5650, 0.1868000030517578125f },
    { 5841, 0.18899999558925628662109375f },
    { 6035, 0.1913000047206878662109375f },
    { 6231, 0.1938000023365020751953125f },
    { 6429, 0.19640000164508819580078125f },
    { 6630, 0.1992000043392181396484375f },
    { 6834, 0.20229999721050262451171875f },
    { 7041, 0.2055999934673309326171875f },
    { 7252, 0.20909999310970306396484375f },
    { 7466, 0.21289999783039093017578125f },
    { 7684, 0.21699999272823333740234375f },
    { 7906, 0.22149999439716339111328125f },
    { 8133, 0.2263000011444091796875f },
    { 8365, 0.23160000145435333251953125f },
    { 8602, 0.23749999701976776123046875f },
    { 8845, 0.24220000207424163818359375f },
    { 8969, 0.24570000171661376953125f },
    { 9095, 0.24920000135898590087890625f },
    { 9223, 0.2529999911785125732421875f },
    { 9352, 0.2569999992847442626953125f },
    { 9484, 0.261200010776519775390625f },
    { 9617, 0.2657000124454498291015625f },
    { 9753, 0.270500004291534423828125f },
    { 9892, 0.2755999863147735595703125f },
    { 10033, 0.2811000049114227294921875f },
    { 10177, 0.2869000136852264404296875f },
    { 10324, 0.2931999862194061279296875f },
    { 10474, 0.300000011920928955078125f },
    { 10628, 0.3073999881744384765625f },
    { 10785, 0.31540000438690185546875f },
    { 10946, 0.3240999877452850341796875f },
    { 11112, 0.33120000362396240234375f },
    { 11197, 0.3361999988555908203125f },
    { 11283, 0.3415000140666961669921875f },
    { 11371, 0.3470999896526336669921875f },
    { 11460, 0.352999985218048095703125f },
    { 11550, 0.359200000762939453125f },
    { 11642, 0.3657999932765960693359375f },
    { 11736, 0.37279999256134033203125f },
    { 11831, 0.380299985408782958984375f },
    { 11928, 0.3882000148296356201171875f },
    { 12028, 0.3968000113964080810546875f },
    { 12129, 0.40590000152587890625f },
    { 12233, 0.4158000051975250244140625f },
    { 12340, 0.426400005817413330078125f },
    { 12449, 0.4379999935626983642578125f },
    { 12561, 0.4507000148296356201171875f },
    { 12676, 0.460900008678436279296875f },
    { 12735, 0.468100011348724365234375f },
    { 12795, 0.4758000075817108154296875f },
    { 12856, 0.483799993991851806640625f },
    { 12918, 0.4923000037670135498046875f },
    { 12981, 0.501200020313262939453125f },
    { 13045, 0.5106999874114990234375f },
    { 13111, 0.52079999446868896484375f },
    { 13177, 0.531400024890899658203125f },
    { 13245, 0.542900025844573974609375f },
    { 13315, 0.555100023746490478515625f },
    { 13386, 0.56819999217987060546875f },
    { 13459, 0.582300007343292236328125f },
    { 13533, 0.597500026226043701171875f },
    { 13610, 0.614000022411346435546875f },
    { 13688, 0.63209998607635498046875f },
    { 13769, 0.64670002460479736328125f },
    { 13810, 0.657000005245208740234375f },
    { 13853, 0.667900025844573974609375f },
    { 13895, 0.679300010204315185546875f },
    { 13939, 0.691399991512298583984375f },
    { 13983, 0.7042000293731689453125f },
    { 14028, 0.71770000457763671875f },
    { 14074, 0.73199999332427978515625f },
    { 14121, 0.74720001220703125f },
    { 14169, 0.7634999752044677734375f },
    { 14218, 0.78079998493194580078125f },
    { 14267, 0.799499988555908203125f },
    { 14319, 0.819500029087066650390625f },
    { 14371, 0.84119999408721923828125f },
    { 14425, 0.864700019359588623046875f },
    { 14480, 0.890299975872039794921875f },
    { 14537, 0.9110000133514404296875f },
    { 14566, 0.925700008869171142578125f },
    { 14596, 0.94110000133514404296875f },
    { 14626, 0.957400023937225341796875f },
    { 14657, 0.974500000476837158203125f },
    { 14688, 0.992600023746490478515625f },
    { 14720, 1.01170003414154052734375f },
    { 14752, 1.0320999622344970703125f },
    { 14785, 1.053699970245361328125f },
    { 14819, 1.0766999721527099609375f },
    { 14853, 1.1013000011444091796875f },
    { 14889, 1.12769997119903564453125f },
    { 14925, 1.15620005130767822265625f },
    { 14962, 1.18690001964569091796875f },
    { 15000, 1.22019994258880615234375f },
    { 15039, 1.2565000057220458984375f },
    { 15079, 1.28579998016357421875f },
    { 15099, 1.30659997463226318359375f },
    { 15120, 1.3285000324249267578125f },
    { 15142, 1.351500034332275390625f },
    { 15163, 1.37580001354217529296875f },
    { 15185, 1.4014999866485595703125f },
    { 15208, 1.42859995365142822265625f },
    { 15231, 1.45739996433258056640625f },
    { 15254, 1.48800003528594970703125f },
    { 15278, 1.52059996128082275390625f },
    { 15302, 1.555500030517578125f },
    { 15327, 1.5929000377655029296875f },
    { 15352, 1.633100032806396484375f },
    { 15378, 1.676599979400634765625f },
    { 15405, 1.723700046539306640625f },
    { 15433, 1.7750999927520751953125f },
    { 15461, 1.816699981689453125f },
    { 15476, 1.84609997272491455078125f },
    { 15491, 1.8770999908447265625f },
    { 15506, 1.90970003604888916015625f },
    { 15521, 1.94410002231597900390625f },
    { 15536, 1.98039996623992919921875f },
    { 15552, 2.0188000202178955078125f },
    { 15568, 2.0594999790191650390625f },
    { 15585, 2.102799892425537109375f },
    { 15602, 2.1489999294281005859375f },
    { 15619, 2.198299884796142578125f },
    { 15636, 2.2513000965118408203125f },
    { 15655, 2.30819988250732421875f },
    { 15673, 2.369699954986572265625f },
    { 15692, 2.436399936676025390625f },
    { 15711, 2.5090999603271484375f },
    { 15731, 2.5678999423980712890625f },
    { 15742, 2.609600067138671875f },
    { 15752, 2.653500080108642578125f },
    { 15763, 2.6995999813079833984375f },
    { 15774, 2.748199939727783203125f },
    { 15785, 2.799499988555908203125f },
    { 15796, 2.85389995574951171875f },
    { 15807, 2.91149997711181640625f },
    { 15819, 2.9728000164031982421875f },
    { 15831, 3.0381000041961669921875f },
    { 15843, 3.1078999042510986328125f },
    { 15855, 3.1828000545501708984375f },
    { 15868, 3.2632999420166015625f },
    { 15881, 3.35039997100830078125f },
    { 15895, 3.4447000026702880859375f },
    { 15908, 3.5476000308990478515625f },
    { 15923, 3.63070011138916015625f },
    { 15930, 3.6896998882293701171875f },
    { 15937, 3.751699924468994140625f },
    { 15945, 3.816999912261962890625f },
    { 15952, 3.8856999874114990234375f },
    { 15960, 3.958300113677978515625f },
    { 15968, 4.0352001190185546875f },
    { 15976, 4.11670017242431640625f },
    { 15984, 4.203400135040283203125f },
    { 15993, 4.29580020904541015625f },
    { 16001, 4.39449977874755859375f },
    { 16010, 4.500400066375732421875f },
    { 16019, 4.61439990997314453125f },
    { 16028, 4.737400054931640625f },
    { 16038, 4.87090015411376953125f },
    { 16048, 5.016399860382080078125f },
    { 16058, 5.13399982452392578125f },
    { 16063, 5.217500209808349609375f },
    { 16068, 5.305200099945068359375f },
    { 16073, 5.39739990234375f },
    { 16079, 5.494699954986572265625f },
    { 16084, 5.597400188446044921875f },
    { 16090, 5.706099987030029296875f },
    { 16095, 5.821400165557861328125f },
    { 16101, 5.94390010833740234375f },
    { 16107, 6.0746002197265625f },
    { 16113, 6.2143001556396484375f },
    { 16119, 6.364099979400634765625f },
    { 16126, 6.52519989013671875f },
    { 16132, 6.69929981231689453125f },
    { 16139, 6.888100147247314453125f },
    { 16146, 7.093800067901611328125f },
    { 16153, 7.319200038909912109375f },
    { 16160, 7.5673999786376953125f },
    { 16168, 7.842899799346923828125f },
    { 16176, 8.150699615478515625f },
    { 16184, 8.49800014495849609375f },
    { 16192, 8.8938999176025390625f },
    { 16201, 9.350799560546875f },
    { 16211, 9.8864002227783203125f },
    { 16221, 10.52610015869140625f },
    { 16231, 11.30889987945556640625f },
    { 16242, 12.29769992828369140625f },
    { 16255, 13.60249996185302734375f },
    { 16268, 15.43949985504150390625f },
    { 16284, 18.313999176025390625f },
    { 16302, 23.8672008514404296875f },
    { 16326, 57.62030029296875f },
    { 16383, -0.0003000000142492353916168212890625f },
};
unsigned short bFastATanTable[258] = {
    0, 41, 81, 122, 163, 204, 244, 285, 326, 367, 407, 448,
    489, 529, 570, 610, 651, 692, 732, 773, 813, 854, 894, 935,
    975, 1015, 1056, 1096, 1136, 1177, 1217, 1257, 1297, 1337, 1377, 1417,
    1457, 1497, 1537, 1577, 1617, 1656, 1696, 1736, 1775, 1815, 1854, 1894,
    1933, 1973, 2012, 2051, 2090, 2129, 2168, 2207, 2246, 2285, 2324, 2363,
    2401, 2440, 2478, 2517, 2555, 2594, 2632, 2670, 2708, 2746, 2784, 2822,
    2860, 2897, 2935, 2973, 3010, 3047, 3085, 3122, 3159, 3196, 3233, 3270,
    3307, 3344, 3380, 3417, 3453, 3490, 3526, 3562, 3599, 3635, 3670, 3706,
    3742, 3778, 3813, 3849, 3884, 3920, 3955, 3990, 4025, 4060, 4095, 4129,
    4164, 4199, 4233, 4267, 4302, 4336, 4370, 4404, 4438, 4471, 4505, 4539,
    4572, 4605, 4639, 4672, 4705, 4738, 4771, 4803, 4836, 4869, 4901, 4933,
    4966, 4998, 5030, 5062, 5094, 5125, 5157, 5188, 5220, 5251, 5282, 5313,
    5344, 5375, 5406, 5437, 5467, 5498, 5528, 5559, 5589, 5619, 5649, 5679,
    5708, 5738, 5768, 5797, 5826, 5856, 5885, 5914, 5943, 5972, 6000, 6029,
    6058, 6086, 6114, 6142, 6171, 6199, 6227, 6254, 6282, 6310, 6337, 6365,
    6392, 6419, 6446, 6473, 6500, 6527, 6554, 6580, 6607, 6633, 6660, 6686,
    6712, 6738, 6764, 6790, 6815, 6841, 6867, 6892, 6917, 6943, 6968, 6993,
    7018, 7043, 7068, 7092, 7117, 7141, 7166, 7190, 7214, 7238, 7262, 7286,
    7310, 7334, 7358, 7381, 7405, 7428, 7451, 7475, 7498, 7521, 7544, 7566,
    7589, 7612, 7635, 7657, 7679, 7702, 7724, 7746, 7768, 7790, 7812, 7834,
    7856, 7877, 7899, 7920, 7942, 7963, 7984, 8005, 8026, 8047, 8068, 8089,
    8110, 8131, 8151, 8172, 8192, 8192,
};
short bSinTable[513] = {
    0, 402, 804, 1206, 1607, 2009, 2410, 2811, 3211, 3611, 4011, 4409,
    4807, 5205, 5601, 5997, 6392, 6786, 7179, 7571, 7961, 8351, 8739, 9126,
    9511, 9895, 10278, 10659, 11038, 11416, 11792, 12166, 12539, 12909, 13278, 13645,
    14009, 14372, 14732, 15090, 15446, 15799, 16150, 16499, 16845, 17189, 17530, 17868,
    18204, 18537, 18867, 19194, 19519, 19840, 20159, 20474, 20787, 21096, 21402, 21705,
    22005, 22301, 22594, 22883, 23169, 23452, 23731, 24007, 24278, 24547, 24811, 25072,
    25329, 25582, 25831, 26077, 26318, 26556, 26790, 27019, 27245, 27466, 27683, 27896,
    28105, 28310, 28510, 28706, 28898, 29085, 29268, 29447, 29621, 29791, 29956, 30117,
    30273, 30424, 30571, 30714, 30852, 30985, 31113, 31237, 31356, 31471, 31580, 31685,
    31785, 31880, 31971, 32057, 32138, 32214, 32285, 32351, 32413, 32469, 32521, 32568,
    32610, 32647, 32679, 32706, 32728, 32745, 32758, 32765, 32767, 32765, 32758, 32745,
    32728, 32706, 32679, 32647, 32610, 32568, 32521, 32470, 32413, 32352, 32285, 32214,
    32138, 32057, 31972, 31881, 31786, 31686, 31581, 31471, 31357, 31238, 31114, 30986,
    30853, 30715, 30572, 30425, 30274, 30118, 29957, 29792, 29622, 29448, 29270, 29087,
    28899, 28708, 28512, 28311, 28107, 27898, 27685, 27468, 27246, 27021, 26791, 26558,
    26320, 26079, 25833, 25584, 25331, 25074, 24813, 24549, 24280, 24009, 23733, 23454,
    23172, 22886, 22596, 22303, 22007, 21707, 21404, 21098, 20789, 20477, 20161, 19843,
    19521, 19197, 18870, 18539, 18206, 17871, 17532, 17191, 16848, 16502, 16153, 15802,
    15448, 15093, 14735, 14374, 14012, 13647, 13281, 12912, 12542, 12169, 11795, 11419,
    11041, 10662, 10281, 9898, 9514, 9129, 8742, 8354, 7964, 7574, 7182, 6789,
    6395, 6000, 5604, 5208, 4810, 4412, 4014, 3614, 3214, 2814, 2413, 2012,
    1610, 1209, 807, 405, 3, -399, -801, -1203, -1605, -2006, -2407, -2808,
    -3209, -3609, -4008, -4407, -4805, -5202, -5599, -5995, -6390, -6783, -7176, -7568,
    -7959, -8348, -8736, -9123, -9509, -9893, -10276, -10657, -11036, -11414, -11790, -12164,
    -12537, -12907, -13276, -13642, -14007, -14369, -14730, -15088, -15444, -15797, -16148, -16497,
    -16843, -17187, -17528, -17866, -18202, -18535, -18865, -19192, -19517, -19838, -20157, -20473,
    -20785, -21094, -21400, -21703, -22003, -22299, -22592, -22882, -23168, -23450, -23729, -24005,
    -24277, -24545, -24810, -25071, -25328, -25581, -25830, -26076, -26317, -26555, -26788, -27018,
    -27243, -27465, -27682, -27895, -28104, -28309, -28509, -28705, -28897, -29084, -29267, -29446,
    -29620, -29790, -29955, -30116, -30272, -30424, -30571, -30713, -30851, -30984, -31113, -31237,
    -31356, -31470, -31580, -31685, -31785, -31880, -31971, -32057, -32138, -32214, -32285, -32351,
    -32413, -32469, -32521, -32568, -32610, -32647, -32679, -32706, -32728, -32746, -32758, -32765,
    -32768, -32766, -32758, -32746, -32729, -32707, -32680, -32648, -32611, -32569, -32522, -32471,
    -32414, -32353, -32286, -32215, -32139, -32058, -31973, -31882, -31787, -31687, -31582, -31473,
    -31358, -31239, -31116, -30987, -30854, -30716, -30574, -30427, -30276, -30119, -29959, -29794,
    -29624, -29450, -29271, -29088, -28901, -28709, -28514, -28313, -28109, -27900, -27687, -27470,
    -27248, -27023, -26794, -26560, -26323, -26081, -25836, -25586, -25333, -25076, -24816, -24551,
    -24283, -24011, -23736, -23457, -23174, -22888, -22599, -22306, -22010, -21710, -21407, -21101,
    -20792, -20480, -20164, -19846, -19524, -19200, -18873, -18542, -18210, -17874, -17535, -17194,
    -16851, -16505, -16156, -15805, -15452, -15096, -14738, -14378, -14015, -13651, -13284, -12916,
    -12545, -12173, -11798, -11422, -11045, -10665, -10284, -9902, -9518, -9132, -8745, -8357,
    -7968, -7577, -7185, -6792, -6398, -6004, -5608, -5211, -4814, -4416, -4017, -3618,
    -3218, -2817, -2417, -2015, -1614, -1212, -810, -408, 0,
};
unsigned short bFixATanTableLow[129] = {
    0, 325, 651, 974, 1297, 1616, 1933, 2246, 2555, 2859, 3159, 3453,
    3742, 4024, 4301, 4572, 4836, 5093, 5344, 5588, 5826, 6057, 6282, 6500,
    6711, 6917, 7116, 7310, 7497, 7679, 7855, 8026, 8191, 8352, 8507, 8658,
    8804, 8946, 9083, 9217, 9346, 9471, 9593, 9710, 9825, 9936, 10044, 10149,
    10250, 10349, 10445, 10539, 10630, 10718, 10804, 10887, 10969, 11048, 11125, 11200,
    11273, 11344, 11414, 11481, 11547, 11612, 11675, 11736, 11796, 11854, 11911, 11967,
    12021, 12074, 12126, 12177, 12227, 12275, 12323, 12369, 12415, 12459, 12503, 12545,
    12587, 12628, 12668, 12707, 12746, 12783, 12820, 12857, 12892, 12927, 12961, 12995,
    13028, 13060, 13092, 13123, 13153, 13183, 13213, 13242, 13270, 13298, 13325, 13352,
    13379, 13405, 13431, 13456, 13481, 13505, 13529, 13553, 13576, 13599, 13621, 13644,
    13665, 13687, 13708, 13729, 13749, 13769, 13789, 13809, 13828,
};
unsigned short bFixATanTableHigh[129] = {
    0, 2555, 4836, 6711, 8191, 9346, 10250, 10969, 11547, 12021, 12415, 12746,
    13028, 13270, 13481, 13665, 13828, 13973, 14103, 14219, 14325, 14420, 14508, 14587,
    14661, 14729, 14791, 14849, 14903, 14954, 15001, 15045, 15086, 15125, 15162, 15197,
    15229, 15260, 15290, 15317, 15344, 15369, 15393, 15416, 15438, 15459, 15479, 15498,
    15516, 15534, 15551, 15567, 15583, 15598, 15612, 15626, 15640, 15653, 15665, 15677,
    15689, 15701, 15712, 15722, 15732, 15742, 15752, 15762, 15771, 15780, 15788, 15796,
    15805, 15813, 15820, 15828, 15835, 15842, 15849, 15856, 15862, 15869, 15875, 15881,
    15887, 15893, 15899, 15904, 15910, 15915, 15920, 15925, 15930, 15935, 15940, 15945,
    15949, 15954, 15958, 15962, 15967, 15971, 15975, 15979, 15983, 15986, 15990, 15994,
    15997, 16001, 16004, 16008, 16011, 16014, 16018, 16021, 16024, 16027, 16030, 16033,
    16036, 16039, 16042, 16044, 16047, 16050, 16052, 16055, 16058,
};

// PC 0x0045D9E0; bRandom__FfPUi
float bRandom(float range, unsigned int* seed)
{
    unsigned int* const& state = seed;
    const unsigned int next = *state % 0x7fffffffu;
    const unsigned int temp = *state ^ 0x1d872b41u;
    const unsigned int shifted = temp ^ (temp >> 5);
    *state = (shifted << 27) ^ shifted ^ temp;
    return static_cast<float>(next) * range * 0.0000000004656612873077392578125f;
}

// PC 0x0045DA70; bRandom__Ff
float bRandom(float range)
{
    const unsigned int next = bDefaultSeed % 0x7fffffffu;
    const unsigned int temp = bDefaultSeed ^ 0x1d872b41u;
    const unsigned int shifted = temp ^ (temp >> 5);
    bDefaultSeed = (shifted << 27) ^ shifted ^ temp;
    return static_cast<float>(next) * range * 0.0000000004656612873077392578125f;
}

// PC 0x0045DAC0; bFMod__Fff
float bFMod(float a, float b)
{
    b = static_cast<float>(fabs(b));
    const float c = a / b;
    float d = static_cast<int>(c);
    if (d > c)
        d -= 1.0f;
    return (c - d) * b;
}

extern "C" const float _mwpc_real_40c90fdb_at_00894218;
extern "C" const float _mwpc_real_40490fdb_at_00894214;
// PC 0x0045DB30; bSin__FUs
#if defined(_MSC_VER) && defined(_M_IX86)
#if _MSC_VER >= 1400
#pragma float_control(precise, off, push)
#endif
#endif
float bSin(unsigned short angle)
{
    float a = static_cast<float>(angle) * 0.0000958738019107840955257415771484375f;
    float flip_sign = 1.0f;
    if (a >= 4.7123889923095703125f) {
        a -= _mwpc_real_40c90fdb_at_00894218;
    } else if (a >= 1.57079637050628662109375f) {
        a -= _mwpc_real_40490fdb_at_00894214;
        flip_sign = -1.0f;
    }
    const float a2 = a * a;
    const float a3 = a2 * a;
    const float a5 = a3 * a2;
    const float a7 = a5 * a2;
    float result_sin = a - a3 * 0.16666667163372039794921875f;
    result_sin += a5 * 0.008333333767950534820556640625f;
    result_sin -= a7 * 0.000198412701138295233249664306640625f;
    const float a9 = a7 * a2;
    result_sin += a9 * 0.000002755731884462875314056873321533203125f;
    return static_cast<float>(result_sin * flip_sign);
}
#if defined(_MSC_VER) && defined(_M_IX86)
#if _MSC_VER >= 1400
#pragma float_control(pop)
#endif
#endif

// PC 0x0045DC10; bSinCos__FPfT0Us
void bSinCos(float* presult_sin, float* presult_cos, unsigned short angle)
{
    float a = static_cast<float>(angle) * 0.0000958738019107840955257415771484375f;
    float flip_sign = 1.0f;
    if (a >= 4.7123889923095703125f) {
        a -= _mwpc_real_40c90fdb_at_00894218;
    } else if (a >= 1.57079637050628662109375f) {
        a -= _mwpc_real_40490fdb_at_00894214;
        flip_sign = -1.0f;
    }
    const float a2 = a * a;
    const float a3 = a2 * a;
    const float a4 = static_cast<float>(a2 * a2);
    const float a5 = a3 * a2;
    const float a6 = static_cast<float>(a4 * a2);
    const float a7 = a5 * a2;
    const float a8 = static_cast<float>(a6 * a2);
    const float a9 = a7 * a2;
    *presult_sin = static_cast<float>((a - a3 * 0.16666667163372039794921875f + a5 * 0.008333333767950534820556640625f
                  - a7 * 0.000198412701138295233249664306640625f + a9 * 0.000002755731884462875314056873321533203125f) * flip_sign);
    *presult_cos = static_cast<float>((1.0f - 0.5f * a2 + a4 * 0.0416666679084300994873046875f
                  - a6 * 0.001388888922519981861114501953125f + a8 * 0.000024801587642286904156208038330078125f
                  - a8 * a2 * 0.00000027557319981497130356729030609130859375f) * flip_sign);
}

// PC 0x0045DD10; bASin__Ff
unsigned short bASin(float x)
{
    int negative = 0;
    if (x < 0.0f) { negative = 1; x = -x; }
    if (x >= 1.0f) return static_cast<unsigned short>(negative ? 0xc000 : 0x4000);
    const int fix_x = static_cast<int>(static_cast<long long>(static_cast<float>(x) * 65536.0f));
    int table_number = 0;
    int table_size = 0x8000;
    int table_top = table_size;
    while (fix_x >= table_top && table_number < 11) {
        table_size >>= 1;
        table_top += table_size;
        ++table_number;
    }
    const int table_bottom = table_top - table_size;
    const int table_index = (fix_x - table_bottom) >> (11 - table_number);
    const int table_spacing = table_size >> 4;
    const float table_x = static_cast<float>(table_bottom + table_index * table_spacing) * 0.0000152587890625f;
    const float remainder_x = x - table_x;
    const float slope = bASinTable[16 * table_number + table_index].Slope;
    const long long correction = static_cast<long long>(remainder_x * slope * -65536.0f);
    const unsigned short a = static_cast<unsigned short>(bASinTable[16 * table_number + table_index].Angle - static_cast<unsigned short>(correction));
    if (negative) return static_cast<unsigned short>(0x10000u - a);
    return a;
}

// PC 0x0045DDF0; bFastATan__Fff
unsigned short bFastATan(float x, float y)
{
    int quad = 0;
    if (x < 0.0f) { quad = 1; x = -x; }
    if (y < 0.0f) { quad ^= 3; y = -y; }
    unsigned short angle;
    if (x > y) {
        const float r = y / x;
        const int index = static_cast<int>(static_cast<long long>(r * -256.0f));
        angle = bFastATanTable[-index];
    } else if (y > x) {
        const float r = x / y;
        const int index = static_cast<int>(static_cast<long long>(r * -256.0f));
        angle = static_cast<unsigned short>(0x4000 - bFastATanTable[-index]);
    } else {
        angle = y == 0.0f ? 0 : 0x2000;
    }
    if (quad == 0) return angle;
    if (quad == 3) return static_cast<unsigned short>(0u - angle);
    if (quad == 1) return static_cast<unsigned short>(0x8000u - angle);
    return static_cast<unsigned short>(angle + 0x8000u);
}

// PC 0x0045DED0; bATan__Fff
unsigned short bATan(float x, float y)
{
    int quad = 0;
    if (x < 0.0f) { quad = 1; x = -x; }
    if (y < 0.0f) { quad ^= 3; y = -y; }
    unsigned short angle;
    if (x > y) {
        const float r = y / x;
        const int fixed_ratio = static_cast<int>(static_cast<long long>(r * 65536.0f));
        const unsigned short* table = bFastATanTable + (fixed_ratio >> 8);
        const int interpolation = (static_cast<int>(table[1]) - table[0]) * (fixed_ratio & 255) >> 8;
        angle = static_cast<unsigned short>(table[0] + interpolation);
    } else if (y > x) {
        const float r = x / y;
        const int fixed_ratio = static_cast<int>(static_cast<long long>(r * 65536.0f));
        const unsigned short* table = bFastATanTable + (fixed_ratio >> 8);
        const int interpolation = (static_cast<int>(table[1]) - table[0]) * (fixed_ratio & 255) >> 8;
        angle = static_cast<unsigned short>(0x4000 - interpolation - table[0]);
    } else {
        angle = y == 0.0f ? 0 : 0x2000;
    }
    if (quad == 0) return angle;
    if (quad == 3) return static_cast<unsigned short>(0u - angle);
    if (quad == 1) return static_cast<unsigned short>(0x8000u - angle);
    return static_cast<unsigned short>(angle + 0x8000u);
}

unsigned short bOldATan(float x, float y)
{
    int quad = 0;
    if (x < 0.0f)
        quad = 1;
    if (y < 0.0f)
        quad ^= 3;
    const float absoluteY = std::fabs(y);
    const float absoluteX = std::fabs(x);
    const double squared = static_cast<double>(x) * x + static_cast<double>(y) * y;
    const volatile float storedSquared = static_cast<float>(squared);
    float ratio = 0.0f;
    unsigned short accurate_angle;
    if (absoluteY < absoluteX)
    {
        if (squared > 0.0001f && y != 0.0f)
            ratio = absoluteY / std::sqrt(storedSquared);
        accurate_angle = bASin(ratio);
    }
    else
    {
        if (squared > 0.0001f && x != 0.0f)
            ratio = absoluteX / std::sqrt(storedSquared);
        accurate_angle = static_cast<unsigned short>(0x4000u - bASin(ratio));
    }
    if (quad == 0)
        return accurate_angle;
    if (quad == 3)
        return static_cast<unsigned short>(0x10000u - accurate_angle);
    if (quad == 1)
        return static_cast<unsigned short>(0x8000u - accurate_angle);
    return static_cast<unsigned short>(accurate_angle + 0x8000u);
}

void bFixSinCos(int* result_sin, int* result_cos, unsigned short angle)
{
    const short* sineEntry = bSinTable + (angle >> 7);
    const int sineBase = static_cast<int>(sineEntry[0]) * 2;
    const int sineNext = static_cast<int>(sineEntry[1]) * 2;
    const unsigned int sineRatio = static_cast<unsigned int>(angle & 127u) << 9;
    const int sineProduct = static_cast<int>(
        static_cast<unsigned int>(sineNext - sineBase) * sineRatio);
    *result_sin = (sineProduct >> 16) + sineBase;

    const unsigned short cosineAngle = static_cast<unsigned short>(angle + 0x4000u);
    const short* cosineEntry = bSinTable + (cosineAngle >> 7);
    const int cosineBase = static_cast<int>(cosineEntry[0]) * 2;
    const int cosineNext = static_cast<int>(cosineEntry[1]) * 2;
    const unsigned int cosineRatio = static_cast<unsigned int>(cosineAngle & 127u) << 9;
    const int cosineProduct = static_cast<int>(
        static_cast<unsigned int>(cosineNext - cosineBase) * cosineRatio);
    *result_cos = (cosineProduct >> 16) + cosineBase;
}

float DegreesFromBinaryAngle(unsigned short angle)
{
    return static_cast<float>(static_cast<float>(angle) * 0.0054931640625f);
}

#pragma inline_depth(0)
#pragma optimize("y", off)
float TangentFromBinaryAngle(unsigned short angle)
{
    const float sine = bSin(angle);
    return sine / bCos(angle);
}
#pragma optimize("", on)
#pragma inline_depth()

// PC 0x0045DFF0; bFixSin__FUs
int bFixSin(unsigned short angle)
{
    const short* table_entry = bSinTable + (angle >> 7);
    const int a = static_cast<int>(table_entry[0]) * 2;
    const int b = static_cast<int>(table_entry[1]) * 2;
    const int interpolation_ratio = (angle & 127) << 9;
    const int product = static_cast<int>(static_cast<unsigned int>(b - a) * static_cast<unsigned int>(interpolation_ratio));
    return (product >> 16) + a;
}

// PC 0x0045E030; bFixATan__Fi
unsigned short bFixATan(int x)
{
    int negative = 0;
    if (x < 0) {
        negative = 1;
        x = static_cast<int>(0u - static_cast<unsigned int>(x));
    }
    unsigned short a, b;
    int interpolation_ratio;
    if (x < 0x200000) {
        if (x < 0x40000) {
            const unsigned short* table_entry = bFixATanTableLow + (x >> 11);
            a = table_entry[0]; b = table_entry[1];
            interpolation_ratio = (x & 0x7ff) << 5;
        } else {
            const unsigned short* table_entry = bFixATanTableHigh + (x >> 14);
            a = table_entry[0]; b = table_entry[1];
            interpolation_ratio = (x & 0x3fff) << 2;
        }
    } else if (x < 0x1000000) {
        a = 0x3eba; b = 0x3fd7; interpolation_ratio = x >> 8;
    } else {
        a = 0x3fff; b = a; interpolation_ratio = 0;
    }
    const int product = static_cast<int>(static_cast<unsigned int>(static_cast<int>(b) - a) * static_cast<unsigned int>(interpolation_ratio));
    const int answer = (product >> 16) + a;
    return static_cast<unsigned short>(negative ? -answer : answer);
}

// PC 0x0045E0D0; bFixATan__Fii
unsigned short bFixATan(int x, int y)
{
    int quad = 0;
    if (x < 0) { quad = 1; x = static_cast<int>(0u - static_cast<unsigned int>(x)); }
    if (y < 0) { quad ^= 3; y = static_cast<int>(0u - static_cast<unsigned int>(y)); }
    const int angle = x <= (y >> 14) ? 0x4000 : bFixATan(bDiv(y, x));
    switch (quad)
    {
    case 0: return static_cast<unsigned short>(angle);
    case 1: return static_cast<unsigned short>(0x8000 - angle);
    case 2: return static_cast<unsigned short>(angle - 0x8000);
    default: return static_cast<unsigned short>(-angle);
    }
}

// PC 0x0045E160; bToPolar__FP6bPolarPC8bVector2
bPolar* bToPolar(bPolar* dest, const bVector2* cartesian)
{
    const float x = cartesian->x;
    const float y = cartesian->y;
    dest->a = bATan(cartesian->x, y);
    dest->r = static_cast<float>(sqrt(y * y + x * x));
    return dest;
}

// PC 0x0045E1A0; bConvertToBond__FR8bMatrix4RC8bMatrix4
#pragma optimize("y", off)
void bConvertToBond(bMatrix4& dest, const bMatrix4& m)
{
    const float v1x = -m.v1.x;
    const float v1y = m.v1.y;
    const float v1z = -m.v1.z;
    const float v1w = m.v1.w;
    const float v2x = m.v2.x, v2y = m.v2.y, v2z = m.v2.z, v2w = m.v2.w;
    dest.v1.x = -v2y; dest.v1.y = v2z; dest.v1.z = v2x; dest.v1.w = v2w;
    const float v0x = m.v0.x, v0y = m.v0.y, v0z = m.v0.z, v0w = m.v0.w;
    dest.v2.x = -v0y; dest.v2.y = v0z; dest.v2.z = v0x; dest.v2.w = v0w;
    dest.v0.x = v1y; dest.v0.y = v1z; dest.v0.z = v1x; dest.v0.w = v1w;
    const float v3x = m.v3.x, v3y = m.v3.y, v3z = m.v3.z, v3w = m.v3.w;
    dest.v3.x = -v3y; dest.v3.y = v3z; dest.v3.z = v3x; dest.v3.w = v3w;
}
#pragma optimize("", on)

// PC 0x0045E240; bConvertFromBond__FR8bMatrix4RC8bMatrix4
void bConvertFromBond(bMatrix4& dest, const bMatrix4& m)
{
    const float v0x = m.v0.x;
    const float v0y = -m.v0.y;
    const float v0z = -m.v0.z;
    const float v0w = m.v0.w;
    const float v2x = m.v2.x, v2y = m.v2.y, v2z = m.v2.z, v2w = m.v2.w;
    dest.v0.x = v2z; dest.v0.y = -v2x; dest.v0.z = v2y; dest.v0.w = v2w;
    const float v1x = m.v1.x, v1y = m.v1.y, v1z = m.v1.z, v1w = m.v1.w;
    dest.v2.x = v1z; dest.v2.y = -v1x; dest.v2.z = v1y; dest.v2.w = v1w;
    dest.v1.x = v0z; dest.v1.y = v0x; dest.v1.z = v0y; dest.v1.w = v0w;
    const float v3x = m.v3.x, v3y = m.v3.y, v3z = m.v3.z, v3w = m.v3.w;
    dest.v3.x = v3z; dest.v3.y = -v3x; dest.v3.z = v3y; dest.v3.w = v3w;
}

// PC 0x0045E2F0; bMathTimingTest__Fv
void bMathTimingTest()
{
    // The supplied retail PC body is exactly RET; the original function is empty in this build.
}

// PC 00401DA0..00401DB9. Temporary name/placement: R24_CONT_CORE_T0058.
// Equality (including signed zero) and unordered comparisons select b.
float PcScalarMinimum(float a, float b)
{
    return a < b ? a : b;
}

// PC 00401DC0..00401DD9. Temporary name/placement: R24_CONT_CORE_T0059.
// Equality (including signed zero) and unordered comparisons select b.
float PcScalarMaximum(float a, float b)
{
    return a > b ? a : b;
}

// PC 00402060..0040208D; provisional identity R25_RENDER_T0001.
float PcClampScalar(float value, float minimum, float maximum)
{
    const float lowerBounded = value > minimum ? value : minimum;
    return maximum < lowerBounded ? maximum : lowerBounded;
}

// PC 00444FE0..0044506B; provisional identity R25_RENDER_T0003.
bMatrix4* PcCopyMatrix4(bMatrix4* destination, const bMatrix4* source)
{
    {
        const float x = source->v0.x;
        const float y = source->v0.y;
        const float z = source->v0.z;
        const float w = source->v0.w;
        destination->v0.x = x;
        destination->v0.y = y;
        destination->v0.z = z;
        destination->v0.w = w;
    }
    {
        const float x = source->v1.x;
        const float y = source->v1.y;
        const float z = source->v1.z;
        const float w = source->v1.w;
        destination->v1.x = x;
        destination->v1.y = y;
        destination->v1.z = z;
        destination->v1.w = w;
    }
    {
        const float x = source->v2.x;
        const float y = source->v2.y;
        const float z = source->v2.z;
        const float w = source->v2.w;
        destination->v2.x = x;
        destination->v2.y = y;
        destination->v2.z = z;
        destination->v2.w = w;
    }
    {
        const float x = source->v3.x;
        const float y = source->v3.y;
        const float z = source->v3.z;
        const float w = source->v3.w;
        destination->v3.x = x;
        destination->v3.y = y;
        destination->v3.z = z;
        destination->v3.w = w;
    }
    return destination;
}

// PC 004450C0..004450FB; provisional identity R25_RENDER_T0005.
bMatrix4* PcIdentityMatrix4(bMatrix4* destination)
{
    destination->v0.x = 1.0f;
    destination->v0.y = 0.0f;
    destination->v0.z = 0.0f;
    destination->v0.w = 0.0f;
    destination->v1.x = 0.0f;
    destination->v1.y = 1.0f;
    destination->v1.z = 0.0f;
    destination->v1.w = 0.0f;
    destination->v2.x = 0.0f;
    destination->v2.y = 0.0f;
    destination->v2.z = 1.0f;
    destination->v2.w = 0.0f;
    destination->v3.x = 0.0f;
    destination->v3.y = 0.0f;
    destination->v3.z = 0.0f;
    destination->v3.w = 1.0f;
    return destination;
}

// PC 0045F340..0045F371; provisional identity R25_RENDER_T0007.
float PcDistanceVector3(const bVector3* first, const bVector3* second)
{
    const long double x = static_cast<long double>(first->x) - second->x;
    const long double y = static_cast<long double>(first->y) - second->y;
    const long double z = static_cast<long double>(first->z) - second->z;
    return static_cast<float>(std::sqrt((z * z + y * y) + x * x));
}

// PC 0045F380..0045F3BF; provisional identity R25_RENDER_T0009.
float PcDistanceVector4(const bVector4* first, const bVector4* second)
{
    const float x = static_cast<float>(first->x) - second->x;
    const float y = static_cast<float>(first->y) - second->y;
    const float z = static_cast<float>(first->z) - second->z;
    const float w = static_cast<float>(first->w) - second->w;
    return static_cast<float>(std::sqrt(((w * w + z * z) + y * y) + x * x));
}

// PC 0045F490..0045F505; provisional identity R25_RENDER_T0011.
bVector3* PcNormalizeVector3(bVector3* destination, const bVector3* source)
{
    const float z = source->z;
    const float y = source->y;
    const float x = source->x;
    const float length = std::sqrt((x * x + y * y) + z * z);
    const float divisor = length;
    if (divisor != 0.0f)
    {
        const float reciprocal = 1.0f / divisor;
        const volatile float outputZ = source->z;
        const float outputY = source->y;
        destination->x = static_cast<float>(reciprocal * source->x);
        destination->y = static_cast<float>(reciprocal * outputY);
        destination->z = static_cast<float>(reciprocal * outputZ);
    }
    else
    {
        destination->x = 1.0f;
        destination->y = 0.0f;
        destination->z = 0.0f;
    }
    return destination;
}

// PC 0045F510..0045F589; provisional identity R25_RENDER_T0013.
bVector3* PcNormalizeVector3Scaled(bVector3* destination, const bVector3* source, float scale)
{
    const float z = source->z;
    const float y = source->y;
    const float x = source->x;
    const float length = std::sqrt((x * x + y * y) + z * z);
    const float divisor = length / scale;
    if (divisor != 0.0f)
    {
        const float reciprocal = 1.0f / divisor;
        const volatile float outputZ = source->z;
        const float outputY = source->y;
        destination->x = static_cast<float>(reciprocal * source->x);
        destination->y = static_cast<float>(reciprocal * outputY);
        destination->z = static_cast<float>(reciprocal * outputZ);
    }
    else
    {
        destination->x = scale;
        destination->y = 0.0f;
        destination->z = 0.0f;
    }
    return destination;
}

// PC 0045F590..0045F610; provisional identity R25_RENDER_T0015.
bVector4* PcNormalizeVector4XYZ(bVector4* destination, const bVector4* source)
{
    const float w = source->w;
    const float z = source->z;
    const float y = source->y;
    const float x = source->x;
    const float length = std::sqrt(((x * x + y * y) + z * z) + w * w);
    const float divisor = length;
    if (divisor != 0.0f)
    {
        const float reciprocal = 1.0f / divisor;
        const volatile float outputZ = source->z;
        const float outputY = source->y;
        destination->x = static_cast<float>(reciprocal * source->x);
        destination->y = static_cast<float>(reciprocal * outputY);
        destination->z = static_cast<float>(reciprocal * outputZ);
    }
    else
    {
        destination->x = 1.0f;
        destination->y = 0.0f;
        destination->z = 0.0f;
    }
    return destination;
}

// PC 0045F640..0045F673; provisional identity R25_RENDER_T0017.
bVector3* PcScaleAddVector3(bVector3* destination, const bVector3* first, const bVector3* second, float scale)
{
    const float y = scale * second->y + first->y;
    const float z = scale * second->z + first->z;
    const float x = scale * second->x + first->x;
    destination->x = x;
    destination->y = y;
    destination->z = z;
    return destination;
}

// PC 0045F680..0045F6C8; provisional identity R25_RENDER_T0019.
bVector4* PcScaleAddVector4(bVector4* destination, const bVector4* first, const bVector4* second, float scale)
{
    const float ry = scale * second->y + first->y;
    const float rz = scale * second->z + first->z;
    const volatile float rw = scale * second->w + first->w;
    const float rx = scale * second->x + first->x;
    std::memcpy(&destination->w, (const void*)&rw, sizeof(rw));
    destination->x = static_cast<float>(rx);
    destination->y = static_cast<float>(ry);
    destination->z = static_cast<float>(rz);
    return destination;
}

// PC 00401AE0..00401B44; provisional identity R25_RENDER_T0023.
float PcClampedRangeFraction(float value, float minimum, float maximum)
{
    const float width = (maximum) - minimum;
    if (width > 0.0000009999999974752427078783512115478515625f)
    {
        minimum = (value - minimum) / width;
        if (minimum < 1.0f)
        {
            float result = minimum;
            if (0.0f > result) result = 0.0f;
            return result;
        }
        return 1.0f;
    }
    return 0.0f;
}

// PC0045F7C0..0045F7FD; provisional original identity.
bVector3* PcCrossVector3(bVector3* destination, const bVector3* first, const bVector3* second)
{
    const float y = second->x * first->z - second->z * first->x;
    const float z = second->y * first->x - first->y * second->x;
    const float x = second->z * first->y - second->y * first->z;
    destination->x = x;
    destination->y = y;
    destination->z = z;
    return destination;
}

// PC00401D10..00401D28; provisional identity.
float PcScalarAbsoluteOrdered(float value)
{ return value < 0.0f ? -value : value; }

// PC00401D30..00401D63; provisional identity.
float PcClampScalarSymmetric(float value, float limit)
{
    const float upperBounded = value < limit ? value : limit;
    const float lower = -limit;
    return lower > upperBounded ? lower : upperBounded;
}

// PC00401D70..00401D9D; provisional identity.
float PcClampScalarUpperFirst(float value, float minimum, float maximum)
{
    const float upperBounded = value < maximum ? value : maximum;
    return minimum > upperBounded ? minimum : upperBounded;
}

// R25 native 0x00402120; typed by original bVector2 audio callers.
float PcDistanceVector2(const bVector2& first, const bVector2& second)
{
    const long double x=static_cast<long double>(first.x)-second.x;
    const long double y=static_cast<long double>(first.y)-second.y;
    return static_cast<float>(std::sqrt(y*y+x*x));
}


bVector3* PcSetVector3(bVector3* destination, float x, float y, float z)
{ destination->x=x; destination->y=y; destination->z=z; return destination; }


bVector3* PcCopyVector3(bVector3* destination, const bVector3* source)
{
    const float y=source->y, x=source->x, z=source->z;
    destination->x=x; destination->y=y; destination->z=z;
    return destination;
}


bVector3* PcSubtractVector3Snapshot(bVector3* destination, const bVector3* first, const bVector3* second)
{
    const float firstX=first->x,firstY=first->y,firstZ=first->z;
    const float secondX=second->x,secondY=second->y,secondZ=second->z;
    destination->x=firstX-secondX;
    destination->y=firstY-secondY;
    destination->z=firstZ-secondZ;
    return destination;
}


float PcMagnitudeVector3(const bVector3* vector)
{
    const long double z=vector->z,y=vector->y,x=vector->x;
    return static_cast<float>(std::sqrt((x*x+y*y)+z*z));
}


bVector3* PcScaleVector3Snapshot(bVector3* destination, const bVector3* source, float scale)
{
    const float y=source->y,z=source->z;
    destination->x=scale*source->x;
    destination->y=y*scale;
    destination->z=z*scale;
    return destination;
}


bVector4* PcSetVector4FromVector3(bVector4* destination, const bVector3* source, float w)
{
    const float x=source->x,y=source->y,z=source->z;
    destination->x=x; destination->y=y; destination->w=w; destination->z=z;
    return destination;
}


bVector3* PcPermuteVector3NegYZX(bVector3* destination, const bVector3* source)
{
    const float z=source->z,x=source->x,y=source->y;
    destination->x=-y; destination->y=z; destination->z=x;
    return destination;
}


bVector3* PcPermuteVector3ZNegXY(bVector3* destination, const bVector3* source)
{
    const float x=-source->x,z=source->z,y=source->y;
    destination->x=z; destination->y=x; destination->z=y;
    return destination;
}


#pragma optimize("s", on)
bVector2 bVector2::operator-(const bVector2& other) const
{
    return bVector2(x-other.x, y-other.y);
}
#pragma optimize("", on)


bVector3& bVector3::operator*=(float scale)
{
    x=scale*x; y=scale*y; z=scale*z;
    return *this;
}


float PcMilesPerHourToMetresPerSecond(float value)
{ return static_cast<float>(static_cast<float>(value)*0.4470300078392029f); }


float PcDegreesToTurns(float value)
{ return static_cast<float>(static_cast<float>(value)*0.0027777778450399637f); }


float PcTurnsToDegrees(float value)
{ return static_cast<float>(static_cast<float>(value)*360.0f); }


float PcRadiansToTurns(float value)
{ return static_cast<float>(static_cast<float>(value)*0.15915493667125702f); }


float PcTurnsToRadians(float value)
{ return static_cast<float>(static_cast<float>(value)*6.2831854820251465f); }


float PcArcSinTurns(float value)
{ return static_cast<float>(static_cast<float>(std::asin(static_cast<double>(value)))*0.15915493667125702f); }


float PcArcCosTurns(float value)
{ return static_cast<float>(static_cast<float>(std::acos(static_cast<double>(value)))*0.15915493667125702f); }


float PcSinTurns(float value)
{ return static_cast<float>(std::sin(static_cast<float>(value)*6.2831854820251465f)); }


float PcCosTurns(float value)
{ return static_cast<float>(std::cos(static_cast<float>(value)*6.2831854820251465f)); }


bVector3* PcAddVector3Staged(bVector3* destination,const bVector3* first,const bVector3* second)
{
    const long double x=static_cast<long double>(first->x)+second->x;
    const long double y=static_cast<long double>(first->y)+second->y;
    const long double z=static_cast<long double>(first->z)+second->z;
    destination->x=static_cast<float>(x);destination->y=static_cast<float>(y);destination->z=static_cast<float>(z);
    return destination;
}


bVector3* PcSubtractVector3Staged(bVector3* destination,const bVector3* first,const bVector3* second)
{
    bVector3 value(first->x - second->x, first->y - second->y, first->z - second->z);
    destination->x = value.x;
    destination->y = value.y;
    destination->z = value.z;
    return destination;
}


bVector3* PcScaleVector3Staged(bVector3* destination,float scale,const bVector3* source)
{
    bVector3 value(scale * source->x, scale * source->y, scale * source->z);
    destination->x = value.x;
    destination->y = value.y;
    destination->z = value.z;
    return destination;
}


bVector3* PcScaleVector3Staged(bVector3* destination,const bVector3* source,float scale)
{
    const long double x=static_cast<long double>(scale)*source->x;
    const long double y=static_cast<long double>(scale)*source->y;
    const long double z=static_cast<long double>(scale)*source->z;
    destination->x=static_cast<float>(x);destination->y=static_cast<float>(y);destination->z=static_cast<float>(z);
    return destination;
}


bVector2* PcScaleVector2Snapshot(bVector2* destination,const bVector2* source,float scale)
{ const float y=source->y;destination->x=scale*source->x;destination->y=y*scale;return destination; }


bVector4* PcCopyVector4Snapshot(bVector4* destination,const bVector4* source)
{
    const float y = source->y, z = source->z, w = source->w, x = source->x;
    destination->x = x;
    destination->y = y;
    destination->z = z;
    destination->w = w;
    return destination;
}


float PcMagnitudeVector2(const bVector2* vector)
{ const long double x=vector->x,y=vector->y;return static_cast<float>(std::sqrt(y*y+x*x)); }


float PcDotVector4(const bVector4* first,const bVector4* second)
{
    return static_cast<float>(((static_cast<float>(first->w)*second->w+
        static_cast<float>(first->z)*second->z)+
        static_cast<float>(first->y)*second->y)+static_cast<float>(first->x)*second->x);
}


bVector4* PcScaleVector4Snapshot(bVector4* destination,const bVector4* source,float scale)
{
    const float rx = source->x;
    const float ry = source->y;
    const float rz = source->z;
    const float rw = source->w;
    destination->x = static_cast<float>(rx * scale);
    destination->y = static_cast<float>(ry * scale);
    destination->z = static_cast<float>(rz * scale);
    destination->w = static_cast<float>(rw * scale);
    return destination;
}


bVector4* PcPermuteVector4NegYZXW(bVector4* destination,const bVector4* source)
{
    const float ry = source->y;
    const float rz = source->z;
    const float rw = source->w;
    const double rx = source->x;
    destination->x = static_cast<float>(-ry);
    destination->w = static_cast<float>(rw);
    destination->y = static_cast<float>(rz);
    destination->z = static_cast<float>(rx);
    return destination;
}


bVector4* PcPermuteVector4ZNegXYW(bVector4* destination,const bVector4* source)
{
    const float negativeX = -source->x;
    const float w = source->w;
    const float z = source->z;
    const double y = source->y;
    destination->x = z;
    destination->y = negativeX;
    destination->w = w;
    destination->z = static_cast<float>(y);
    return destination;
}


int PcEqualVector3(const bVector3* first,const bVector3* second,float tolerance)
{
    if (std::fabs(first->x-second->x)>tolerance) return 0;
    if (std::fabs(first->y-second->y)>tolerance) return 0;
    if (std::fabs(first->z-second->z)>tolerance) return 0;
    return 1;
}


float PcExponential(float value)
{ return static_cast<float>(std::exp(static_cast<long double>(value))); }


void PcSubtractVector4Sequential(const bVector4* first,const bVector4* second,bVector4* destination)
{
    destination->x=first->x-second->x;destination->y=first->y-second->y;
    destination->z=first->z-second->z;destination->w=first->w-second->w;
}


void PcRotateVector4XYZ(const bVector4* source,const bMatrix4* matrix,bVector4* destination)
{
    const bVector4 value = *source;
    destination->x=static_cast<float>(value.x * matrix->v0.x + value.y * matrix->v1.x + value.z * matrix->v2.x);
    destination->y=static_cast<float>(value.x * matrix->v0.y + value.y * matrix->v1.y + value.z * matrix->v2.y);
    destination->z=static_cast<float>(value.x * matrix->v0.z + value.y * matrix->v1.z + value.z * matrix->v2.z);
    destination->w=source->w;
}


void bVector3::PcAccumulate(const bVector3& source)
{ x=source.x+x;y=source.y+y;z=source.z+z; }


bVector3* PcAddVector3Snapshot(bVector3* destination,const bVector3* first,const bVector3* second)
{
    const float firstX=first->x,firstY=first->y,firstZ=first->z;
    const float secondX=second->x,secondY=second->y,secondZ=second->z;
    destination->x=firstX+secondX;
    destination->y=secondY+firstY;destination->z=secondZ+firstZ;
    return destination;
}


bVector3* PcNegateVector3Snapshot(bVector3* destination,const bVector3* source)
{ const float y=source->y,z=source->z,x=source->x;destination->x=-x;destination->y=-y;destination->z=-z;return destination; }


bVector3* PcMultiplyVector3Components(bVector3* destination,const bVector3* first,const bVector3* second)
{
    const long double y=static_cast<long double>(first->y)*second->y,z=static_cast<long double>(first->z)*second->z;
    destination->x=first->x*second->x;destination->y=static_cast<float>(y);destination->z=static_cast<float>(z);
    return destination;
}


bVector3& bVector3::operator/=(float divisor)
{
    const float reciprocal=1.0f/divisor;
    x=static_cast<float>(reciprocal*x);y=static_cast<float>(reciprocal*y);z=static_cast<float>(reciprocal*z);
    return *this;
}


bVector3& bVector3::operator-=(const bVector3& source)
{ const float sourceY=source.y,sourceZ=source.z;x=x-source.x;y=y-sourceY;z=z-sourceZ;return *this; }


bVector3& bVector3::operator+=(const bVector3& source)
{ const float sourceY=source.y,sourceZ=source.z;x=source.x+x;y=sourceY+y;z=sourceZ+z;return *this; }


bVector4* PcMultiplyVector4Components(bVector4* destination,const bVector4* first,const bVector4* second)
{
    const float ry = first->y * second->y;
    const float rz = first->z * second->z;
    const volatile float rw = first->w * second->w;
    const float rx = first->x * second->x;
    std::memcpy(&destination->w, (const void*)&rw, sizeof(rw));
    destination->x = static_cast<float>(rx);
    destination->y = static_cast<float>(ry);
    destination->z = static_cast<float>(rz);
    return destination;
}


bVector4& bVector4::operator*=(float scale)
{ x=scale*x;y=scale*y;z=scale*z;w=scale*w;return *this; }


bVector4 bVector4::operator+(const bVector4& other) const
{
    const float ry=static_cast<float>(other.y)+y,rz=static_cast<float>(other.z)+z;
    const float rw=other.w+w;
    bVector4 result;result.w=rw;result.x=other.x+x;result.y=static_cast<float>(ry);result.z=static_cast<float>(rz);
    return result;
}


bVector4 bVector4::operator-(const bVector4& other) const
{
    const float ry=static_cast<float>(y)-other.y,rz=static_cast<float>(z)-other.z;
    const float rw=w-other.w;
    bVector4 result;result.w=rw;result.x=x-other.x;result.y=static_cast<float>(ry);result.z=static_cast<float>(rz);
    return result;
}


bMatrix4* PcCopyBasisAndPositionMatrix4(bMatrix4* destination,const bMatrix4* basis,const bVector3* position)
{
    {
        const float x = basis->v0.x;
        const double y = basis->v0.y;
        const float w = basis->v0.w;
        const double z = basis->v0.z;
        destination->v0.x = x;
        destination->v0.y = static_cast<float>(y);
        destination->v0.w = w;
        destination->v0.z = static_cast<float>(z);
    }
    {
        const float x = basis->v1.x;
        const double y = basis->v1.y;
        const float w = basis->v1.w;
        const double z = basis->v1.z;
        destination->v1.x = x;
        destination->v1.y = static_cast<float>(y);
        destination->v1.w = w;
        destination->v1.z = static_cast<float>(z);
    }
    {
        const float x = basis->v2.x;
        const double y = basis->v2.y;
        const float w = basis->v2.w;
        const double z = basis->v2.z;
        destination->v2.x = x;
        destination->v2.y = static_cast<float>(y);
        destination->v2.w = w;
        destination->v2.z = static_cast<float>(z);
    }
    {
        const float x = position->x;
        const double y = position->y;
        const double z = position->z;
        destination->v3.x = x;
        destination->v3.y = static_cast<float>(y);
        destination->v3.w = 1.0f;
        destination->v3.z = static_cast<float>(z);
    }
    return destination;
}


void bMatrix4::PcSetTranslation(const bVector3& position)
{ const float y=position.y,z=position.z,x=position.x;v3.x=x;v3.y=y;v3.z=z; }


void PcClampVector3(bVector3* value,const bVector3* minimum,const bVector3* maximum)
{
    const float x = bMath::Clamp(value->x, minimum->x, maximum->x);
    const float y = bMath::Clamp(value->y, minimum->y, maximum->y);
    const float z = bMath::Clamp(value->z, minimum->z, maximum->z);
    value->x=x;value->y=y;value->z=z;
}


bVector3* PcInterpolateVector3WithSpills(bVector3* destination,const bVector3* first,const bVector3* second,float fraction)
{
    __declspec(align(16)) bVector3 delta;
    delta.x = second->x - first->x;
    delta.y = second->y - first->y;
    delta.z = second->z - first->z;
    const float firstZ = first->z;
    delta.x *= fraction;
    delta.y *= fraction;
    delta.z *= fraction;
    const float firstY = first->y;
    destination->x = delta.x + first->x;
    destination->y = firstY + delta.y;
    destination->z = firstZ + delta.z;
    return destination;
}


bVector3 bVector3::operator+(const bVector3& other) const
{
    const float rx=static_cast<float>(other.x)+x,ry=static_cast<float>(other.y)+y,rz=static_cast<float>(other.z)+z;
    __declspec(align(16)) bVector3 result;result.x=static_cast<float>(rx);result.y=static_cast<float>(ry);result.z=static_cast<float>(rz);return result;
}


bVector3 bVector3::operator-() const
{ const float rx=-x,ry=-y,rz=-z;__declspec(align(16)) bVector3 result;result.x=rx;result.y=ry;result.z=rz;return result; }


bVector3 bVector3::operator*(float scale) const
{
    const float rx=static_cast<float>(scale)*x,ry=static_cast<float>(scale)*y,rz=static_cast<float>(scale)*z;
    __declspec(align(16)) bVector3 result;result.x=static_cast<float>(rx);result.y=static_cast<float>(ry);result.z=static_cast<float>(rz);return result;
}


bVector3 bVector3::operator-(const bVector3& other) const
{
    const float rx=static_cast<float>(x)-other.x,ry=static_cast<float>(y)-other.y,rz=static_cast<float>(z)-other.z;
    __declspec(align(16)) bVector3 result;result.x=static_cast<float>(rx);result.y=static_cast<float>(ry);result.z=static_cast<float>(rz);return result;
}


void PcMultiplyVector3Sequential(const bVector3* first,const bVector3* second,bVector3* destination)
{ destination->x=first->x*second->x;destination->y=first->y*second->y;destination->z=first->z*second->z; }


void PcConjugateQuaternionSequential(const bQuaternion* source,bQuaternion* destination)
{ destination->x=-source->x;destination->y=-source->y;destination->z=-source->z;destination->w=source->w; }


void PcMultiplyQuaternionsReversed(const bQuaternion* first,const bQuaternion* second,bQuaternion* destination)
{
    const bQuaternion result = {
        static_cast<float>((((second->y)*first->z-(second->z)*first->y)+(first->x)*second->w)+(first->w)*second->x),
        static_cast<float>((((first->x)*second->z-(second->x)*first->z)+(first->w)*second->y)+(second->w)*first->y),
        static_cast<float>((((second->x)*first->y-(first->x)*second->y)+(first->w)*second->z)+(second->w)*first->z),
        (((first->w)*second->w-(first->x)*second->x)-(second->y)*first->y)-(second->z)*first->z
    };
    *destination = result;
}


void bQuaternion::PcSetAxisAngleTurns(const bVector3& axis,float turns)
{
    const float halfAngle=(static_cast<float>(turns)*0.5f)*6.2831854820251465f;
    const float sine=std::sin(halfAngle),cosine=std::cos(halfAngle);
    w=static_cast<float>(cosine);
    x=static_cast<float>(sine*axis.x);y=static_cast<float>(sine*axis.y);z=static_cast<float>(sine*axis.z);
}


void PcInterpolateVector3FractionFirst(float fraction,const bVector3* first,const bVector3* second,bVector3* destination)
{
    destination->x=static_cast<float>((static_cast<float>(second->x)-first->x)*fraction+first->x);
    destination->y=static_cast<float>((static_cast<float>(second->y)-first->y)*fraction+first->y);
    destination->z=static_cast<float>((static_cast<float>(second->z)-first->z)*fraction+first->z);
}


void PcQuaternionFromEulerRadians(const bVector3* angles,bQuaternion* destination)
{
    const float halfX=static_cast<float>(angles->x)*0.5f,halfY=static_cast<float>(angles->y)*0.5f;
    const float halfZ=angles->z*0.5f;
    const float cosineX=static_cast<float>(std::cos(halfX)),cosineY=static_cast<float>(std::cos(halfY)),cosineZ=static_cast<float>(std::cos(static_cast<float>(halfZ)));
    const float sineX=static_cast<float>(std::sin(halfX));
    const float sineY=std::sin(halfY),sineZ=std::sin(static_cast<float>(halfZ));
    const float cosineXZ=cosineZ*cosineX;
    const float cosineXSineZ=static_cast<float>(cosineX)*sineZ,sineXCosineZ=static_cast<float>(sineX)*cosineZ;
    const float sineXZ=static_cast<float>(sineZ*sineX);
    destination->x=static_cast<float>(static_cast<float>(cosineY)*sineXCosineZ-cosineXSineZ*sineY);
    destination->y=static_cast<float>(static_cast<float>(cosineXZ)*sineY+static_cast<float>(sineXZ)*cosineY);
    destination->z=static_cast<float>(cosineXSineZ*cosineY-sineXCosineZ*sineY);
    destination->w=static_cast<float>(static_cast<float>(sineXZ)*sineY+static_cast<float>(cosineXZ)*cosineY);
}


void PcCrossVector3Sequential(const bVector3* first,const bVector3* second,bVector3* destination)
{
    destination->x=second->z*first->y-first->z*second->y;
    destination->y=first->z*second->x-first->x*second->z;
    destination->z=first->x*second->y-second->x*first->y;
}


float PcAngleBetweenVector3(const bVector3* first,const bVector3* second)
{
    const float x=static_cast<float>(second->z)*first->y-static_cast<float>(first->z)*second->y;
    const float y=static_cast<float>(first->z)*second->x-static_cast<float>(second->z)*first->x;
    const float z=static_cast<float>(first->x)*second->y-static_cast<float>(second->x)*first->y;
    const float crossLength=std::sqrt((z*z+y*y)+x*x);
    const float dot=(static_cast<float>(first->x)*second->x+static_cast<float>(first->z)*second->z)+static_cast<float>(first->y)*second->y;
    return static_cast<float>(std::atan2(crossLength,dot));
}


void PcNormalizeVector3Unchecked(const bVector3* source,bVector3* destination)
{
    const float z=source->z,y=source->y,x=source->x;
    const float reciprocal=1.0f/std::sqrt((x*x+y*y)+z*z);
    destination->x=static_cast<float>(reciprocal*source->x);
    destination->y=static_cast<float>(reciprocal*source->y);
    destination->z=static_cast<float>(reciprocal*source->z);
}


void PcRotateVector3ByQuaternion(const bQuaternion* quaternion,const bVector3* source,bVector3* destination)
{
    const float twiceX=static_cast<float>(quaternion->x)+quaternion->x,twiceY=static_cast<float>(quaternion->y)+quaternion->y;
    const float twiceZ=quaternion->z+quaternion->z;
    const float xw=static_cast<float>(twiceX*quaternion->w),yw=static_cast<float>(twiceY*quaternion->w),zw=static_cast<float>(static_cast<float>(twiceZ)*quaternion->w);
    const float xx=static_cast<float>(twiceX*quaternion->x),xy=static_cast<float>(twiceY*quaternion->x),xz=static_cast<float>(static_cast<float>(twiceZ)*quaternion->x);
    const float yy=twiceY*quaternion->y,yz=static_cast<float>(twiceZ)*quaternion->y,zz=static_cast<float>(twiceZ)*quaternion->z;
    destination->x=static_cast<float>(((1.0f-(zz+yy))*source->x+(static_cast<float>(xz)+yw)*source->z)+(static_cast<float>(xy)-zw)*source->y);
    destination->y=static_cast<float>(((1.0f-(zz+xx))*source->y+(static_cast<float>(xy)+zw)*source->x)+(yz-xw)*source->z);
    const float z=((1.0f-(yy+xx))*source->z+(static_cast<float>(xz)-yw)*source->x)+(yz+xw)*source->y;
    destination->z=static_cast<float>(z);
}


void PcRotatePoint4ByQuaternion(const bQuaternion* quaternion,const bVector4* source,bVector4* destination)
{
    const float twiceX=(quaternion->x)+quaternion->x,twiceY=(quaternion->y)+quaternion->y;
    const float twiceZ=quaternion->z+quaternion->z;
    const float xw=static_cast<float>(twiceX*quaternion->w),yw=static_cast<float>(twiceY*quaternion->w),zw=static_cast<float>((twiceZ)*quaternion->w);
    const float xx=static_cast<float>(twiceX*quaternion->x),xy=static_cast<float>(twiceY*quaternion->x),xz=static_cast<float>((twiceZ)*quaternion->x);
    const float yy=twiceY*quaternion->y,yz=(twiceZ)*quaternion->y,zz=(twiceZ)*quaternion->z;
    destination->x=static_cast<float>(((1.0f-(zz+yy))*source->x+((xz)+yw)*source->z)+((xy)-zw)*source->y);
    destination->y=static_cast<float>(((1.0f-(zz+xx))*source->y+((xy)+zw)*source->x)+(yz-xw)*source->z);
    const float z=((1.0f-(yy+xx))*source->z+((xz)-yw)*source->x)+(yz+xw)*source->y;
    destination->w=1.0f;destination->z=static_cast<float>(z);
}


void PcQuaternionToMatrix3(const bQuaternion* quaternion,UMath::Matrix3* destination)
{
    const float twiceX=static_cast<float>(quaternion->x)+quaternion->x,twiceY=static_cast<float>(quaternion->y)+quaternion->y;
    const float twiceZ=quaternion->z+quaternion->z;
    const float xw=static_cast<float>(twiceX*quaternion->w),yw=static_cast<float>(twiceY*quaternion->w),zw=static_cast<float>(static_cast<float>(twiceZ)*quaternion->w);
    const float xx=static_cast<float>(twiceX*quaternion->x),xy=static_cast<float>(twiceY*quaternion->x),xz=static_cast<float>(static_cast<float>(twiceZ)*quaternion->x);
    const float yy=twiceY*quaternion->y,yz=static_cast<float>(twiceZ)*quaternion->y,zz=static_cast<float>(twiceZ)*quaternion->z;
    destination->v0.x=static_cast<float>(1.0f-(zz+yy));
    destination->v1.x=static_cast<float>(static_cast<float>(xy)-zw);
    destination->v2.x=static_cast<float>(static_cast<float>(xz)+yw);
    destination->v0.y=static_cast<float>(static_cast<float>(xy)+zw);
    destination->v1.y=static_cast<float>(1.0f-(zz+xx));
    destination->v2.y=static_cast<float>(yz-xw);
    destination->v0.z=static_cast<float>(static_cast<float>(xz)-yw);
    destination->v1.z=static_cast<float>(yz+xw);
    destination->v2.z=static_cast<float>(1.0f-(yy+xx));
}


float PcDeterminant3(float m00,float m01,float m02,float m10,float m11,float m12,float m20,float m21,float m22)
{
    const float z=(static_cast<float>(m10)*m21-static_cast<float>(m11)*m20)*m02;
    const float y=(static_cast<float>(m12)*m20-static_cast<float>(m10)*m22)*m01;
    const float x=(static_cast<float>(m11)*m22-static_cast<float>(m12)*m21)*m00;
    return static_cast<float>((z+y)+x);
}


void PcRestoreQuaternionW(int negativeHemisphere,bQuaternion* quaternion)
{
    const float z=quaternion->z,y=quaternion->y,x=quaternion->x;
    const float square=(x*x+y*y)+z*z;
    if (square>1.0f)
    {
        const float reciprocal=1.0f/std::sqrt(square);
        quaternion->w=0.0f;
        quaternion->x=static_cast<float>(reciprocal*quaternion->x);
        quaternion->y=static_cast<float>(reciprocal*quaternion->y);
        quaternion->z=static_cast<float>(reciprocal*quaternion->z);
    }
    else
    {
        const float w=std::sqrt(1.0f-square);
        quaternion->w=static_cast<float>(w);
        if (negativeHemisphere>0) quaternion->w=static_cast<float>(-w);
    }
}


void PcQuaternionBetweenDirections2(const bVector2* first,const bVector2* second,bQuaternion* destination)
{
    const float secondY=second->y,secondX=second->x,firstY=first->y,firstX=first->x;
    const float dot=static_cast<float>(first->x)*second->x+static_cast<float>(first->y)*second->y;
    destination->x=0.0f;destination->z=0.0f;
    const float firstLength=std::sqrt(static_cast<float>(firstX)*firstX+static_cast<float>(firstY)*firstY);
    const float secondLength=std::sqrt(static_cast<float>(secondX)*secondX+static_cast<float>(secondY)*secondY);
    const float half=(dot/(firstLength*secondLength)+1.0f)*0.5f;
    const float sine=static_cast<float>(std::sqrt(1.0f-half));
    destination->y=sine;destination->w=static_cast<float>(std::sqrt(half));
    if (static_cast<float>(first->x)*second->y-static_cast<float>(first->y)*second->x>0.0f)
        destination->y=sine*-1.0f;
}


int PcWrapPositivePeriod(int value,int period)
{
    if (period > 0)
    {
        while (value < 0)
            value += period;
        return value - (value / period) * period;
    }
    return 0;
}


int PcSignedMenuRemainder(int value,int period)
{
    if (value >= 0)
        return value % period;
    if (period > 1)
    {
        const int magnitude=static_cast<int>(0u-static_cast<unsigned int>(value));
        const int remainder=magnitude%period;
        return static_cast<int>(static_cast<unsigned int>(period)-static_cast<unsigned int>(remainder));
    }
    return 0;
}


void PcQuaternionFromMatrix3(const UMath::Matrix3* source,bQuaternion* destination)
{
    const float diagonalYZ=(source->v1.y)+source->v2.z;
    const float savedDiagonalYZ=static_cast<float>(diagonalYZ);
    const float trace=diagonalYZ+source->v0.x;
    if(trace>0.0f)
    {
        const float root=std::sqrt(trace+1.0f);
        destination->w=static_cast<float>(0.5f*root);
        const float scale=0.5f/root;
        destination->x=static_cast<float>(((source->v1.z)-source->v2.y)*scale);
        destination->y=static_cast<float>(((source->v2.x)-source->v0.z)*scale);
        destination->z=static_cast<float>(((source->v0.y)-source->v1.x)*scale);
        return;
    }
    const bool chooseY=source->v1.y>source->v0.x;
    const float candidate=chooseY?source->v1.y:source->v0.x;
    if(candidate<source->v2.z)
    {
        float scale=std::sqrt(((source->v2.z)-((source->v1.y)+source->v0.x))+1.0f);
        destination->z=static_cast<float>(0.5f*scale);
        if(scale!=0.0f)scale=0.5f/scale;
        destination->w=static_cast<float>(((source->v0.y)-source->v1.x)*scale);
        destination->x=static_cast<float>(((source->v2.x)+source->v0.z)*scale);
        destination->y=static_cast<float>(((source->v2.y)+source->v1.z)*scale);
    }
    else if(chooseY)
    {
        float scale=std::sqrt(((source->v1.y)-((source->v0.x)+source->v2.z))+1.0f);
        destination->y=static_cast<float>(0.5f*scale);
        if(scale!=0.0f)scale=0.5f/scale;
        destination->w=static_cast<float>(((source->v2.x)-source->v0.z)*scale);
        destination->z=static_cast<float>(((source->v2.y)+source->v1.z)*scale);
        destination->x=static_cast<float>(((source->v1.x)+source->v0.y)*scale);
    }
    else
    {
        float scale=std::sqrt(((source->v0.x)-savedDiagonalYZ)+1.0f);
        destination->x=static_cast<float>(0.5f*scale);
        if(scale!=0.0f)scale=0.5f/scale;
        destination->w=static_cast<float>(((source->v1.z)-source->v2.y)*scale);
        destination->y=static_cast<float>(((source->v1.x)+source->v0.y)*scale);
        destination->z=static_cast<float>(((source->v2.x)+source->v0.z)*scale);
    }
}


void PcMultiplyQuaternionXRotation(const bQuaternion* first,const bQuaternion* second,bQuaternion* destination)
{
    destination->x=static_cast<float>((first->x)*second->w+(first->w)*second->x);
    destination->y=static_cast<float>((first->w)*second->y+(second->z)*first->x);
    destination->z=static_cast<float>((first->w)*second->z-(second->y)*first->x);
    destination->w=static_cast<float>((first->w)*second->w-(first->x)*second->x);
}


void PcMultiplyQuaternionZRotation(const bQuaternion* first,const bQuaternion* second,bQuaternion* destination)
{
    destination->x=static_cast<float>((first->x)*second->w-(second->z)*first->y);
    destination->y=static_cast<float>((first->y)*second->w+(second->z)*first->x);
    destination->z=static_cast<float>((second->z)*first->w+(first->z)*second->w);
    destination->w=static_cast<float>((first->w)*second->w-(second->z)*first->z);
}


#pragma optimize("y", off)
void PcComposeQuaternionAxisRotations(const bQuaternion* xRotation,const bQuaternion* yRotation,const bQuaternion* zRotation,bQuaternion* destination)
{
    const float xw=(xRotation->x)*yRotation->w;
    const float wy=(yRotation->y)*xRotation->w;
    const float negativeXY=static_cast<float>(-((yRotation->y)*xRotation->x));
    const float ww=xRotation->w*yRotation->w;
    destination->x=static_cast<float>(xw*zRotation->w-wy*zRotation->z);
    destination->y=static_cast<float>(wy*zRotation->w+xw*zRotation->z);
    destination->z=static_cast<float>((ww)*zRotation->z+(negativeXY)*zRotation->w);
    destination->w=static_cast<float>((ww)*zRotation->w-(negativeXY)*zRotation->z);
}
#pragma optimize("", on)


void BWARE_PC_STDCALL PcTriangleNormalAtMiddle(const bVector3* first,const bVector3* middle,const bVector3* third,bVector4* destination)
{
    const UMath::Vector3 firstEdge = {
        first->x - middle->x, first->y - middle->y, first->z - middle->z
    };
    const UMath::Vector3 thirdEdge = {
        third->x - middle->x, third->y - middle->y, third->z - middle->z
    };
    const UMath::Vector3 normal = {
        thirdEdge.y * firstEdge.z - thirdEdge.z * firstEdge.y,
        thirdEdge.z * firstEdge.x - thirdEdge.x * firstEdge.z,
        thirdEdge.x * firstEdge.y - thirdEdge.y * firstEdge.x
    };
    destination->x = normal.x;
    destination->y = normal.y;
    destination->z = normal.z;
    destination->w = 0.0f;
}


float PcCrossVector2Determinant(const bVector2* first,const bVector2* second)
{ return static_cast<float>(static_cast<float>(second->y)*first->x-static_cast<float>(first->y)*second->x); }


void PcBlendVector2FirstWeight(const bVector2* first,const bVector2* second,float weight,bVector2* destination)
{
    const float remainder=1.0f-weight;
    destination->x=static_cast<float>(static_cast<float>(weight)*first->x+remainder*second->x);
    destination->y=static_cast<float>(remainder*second->y+static_cast<float>(weight)*first->y);
}


void PcScaleVector2InPlace(bVector2* vector,float scale)
{ vector->x=scale*vector->x;vector->y=scale*vector->y; }


void PcScaleVector2Sequential(const bVector2* source,float scale,bVector2* destination)
{ destination->x=scale*source->x;destination->y=scale*source->y; }


void PcMultiplyAddVector2(const bVector2* first,float scale,const bVector2* second,bVector2* destination)
{
    destination->x=scale*first->x+second->x;
    destination->y=scale*first->y+second->y;
}


float PcEvaluateCubic(float parameter,float constant,float linear,float quadratic,float cubic)
{ return static_cast<float>(((static_cast<float>(parameter)*cubic+quadratic)*parameter+linear)*parameter+constant); }


float PcMinimumFloatReferences(const float& first,const float& second)
{ return first<second?first:second; }


float PcMaximumFloatReferences(const float& first,const float& second)
{ return first>second?first:second; }


int PcInsideRadiusXY(float firstX,float firstY,float secondX,float secondY,float radius)
{
    const float x=static_cast<float>(secondX)-firstX;
    const float y=static_cast<float>(secondY)-firstY;
    const float distanceSquared=y*y+x*x;
    return distanceSquared < radius*radius;
}


bool PcEqualVector3Strict(const bVector3* first,const bVector3* second,float tolerance)
{
    if(!(std::fabs(static_cast<float>(first->x)-second->x)<tolerance))return false;
    if(!(std::fabs(static_cast<float>(first->y)-second->y)<tolerance))return false;
    const bool result = std::fabs(static_cast<float>(first->z)-second->z)<tolerance;
    return result;
}


float PcTriangleCrossAtMiddleXZ(const bVector3* first,const bVector3* middle,const bVector3* third)
{ return static_cast<float>((static_cast<long double>(third->z)-middle->z)*(static_cast<long double>(first->x)-middle->x)-(static_cast<long double>(first->z)-middle->z)*(static_cast<long double>(third->x)-middle->x)); }


bVector2 bVector2::operator+(const bVector2& other) const
{
    const long double pc_y=static_cast<long double>(other.y)+y;
    bVector2 result;result.x=other.x+x;result.y=static_cast<float>(pc_y);return result;
}


bVector2 bVector2::operator*(float scale) const
{
    const float pc_x=scale*x;
    const float pc_y=static_cast<float>(scale)*y;
    bVector2 result;result.x=pc_x;result.y=static_cast<float>(pc_y);return result;
}


bVector2& bVector2::operator-=(const bVector2& other)
{ const float pc_other_y=other.y;x-=other.x;y-=pc_other_y;return *this; }


bVector2& bVector2::operator/=(float divisor)
{ const float reciprocal=1.0f/divisor;x=static_cast<float>(reciprocal*x);y=static_cast<float>(reciprocal*y);return *this; }


bVector4* PcAddVector4Snapshot(bVector4* destination,const bVector4* first,const bVector4* second)
{
    const float firstX=first->x,firstY=first->y,firstZ=first->z,firstW=first->w;
    const float secondX=second->x,secondY=second->y,secondZ=second->z,secondW=second->w;
    destination->x=firstX+secondX;destination->y=secondY+firstY;
    destination->z=secondZ+firstZ;destination->w=secondW+firstW;return destination;
}


bVector4* PcSubtractVector4Snapshot(bVector4* destination,const bVector4* first,const bVector4* second)
{
    const float firstX=first->x,firstY=first->y,firstZ=first->z,firstW=first->w;
    const float secondX=second->x,secondY=second->y,secondZ=second->z,secondW=second->w;
    destination->x=firstX-secondX;destination->y=firstY-secondY;
    destination->z=firstZ-secondZ;destination->w=firstW-secondW;return destination;
}


bVector4& bVector4::operator+=(const bVector4& other)
{
    const float pc_y=other.y,pc_z=other.z,pc_w=other.w;
    x=other.x+x;y=pc_y+y;z=pc_z+z;w=pc_w+w;return *this;
}


float bVector3::PcDistanceSquared(const bVector3& other) const
{
    const float pc_z=static_cast<float>(z)-other.z;
    const float pc_y=static_cast<float>(y)-other.y;
    const float pc_x=static_cast<float>(x)-other.x;
    return static_cast<float>((pc_x*pc_x+pc_y*pc_y)+pc_z*pc_z);
}


float PcTriangleCrossXY(const bVector2* anchor,const bVector2* first,const bVector2* second)
{
    return static_cast<float>((static_cast<float>(first->y)-anchor->y)*(static_cast<float>(second->x)-anchor->x)
        -(static_cast<float>(second->y)-anchor->y)*(static_cast<float>(first->x)-anchor->x));
}


bool BWARE_PC_STDCALL PcFloatsWithinTolerance(float first,float second,float tolerance)
{
    if (first < second)
    {
        const float pc_swap=first;
        first=second;
        second=pc_swap;
    }
    if (first-second > tolerance)
        return false;
    return true;
}


void PcInterpolateNormalizedQuaternion(const bQuaternion* first,const bQuaternion* second,bQuaternion* destination,float fraction)
{
    const double x=(static_cast<double>(second->x)-first->x)*fraction+first->x;
    const double y=(static_cast<double>(second->y)-first->y)*fraction+first->y;
    const volatile float z=static_cast<float>((static_cast<double>(second->z)-first->z)*fraction+first->z);
    const double pc_w=(static_cast<double>(second->w)-first->w)*fraction+first->w;
    const volatile float w=static_cast<float>(pc_w);
    const double inverse=1.0/std::sqrt(((pc_w*w+static_cast<double>(z)*z)+y*y)+x*x);
    const volatile float pc_inverse=static_cast<float>(inverse);
    destination->x=static_cast<float>(inverse*x);
    destination->y=static_cast<float>((pc_inverse)*y);
    destination->z=pc_inverse*z;destination->w=pc_inverse*w;
}


#pragma optimize("y", off)
bool PcIntersectPlaneSegment(const bVector3* planePoint,const bVector3* end,const bVector3* normal,bVector3* intersection,const bVector3* start)
{
    const float px=(planePoint->x)-start->x;
    const float py=(planePoint->y)-start->y;
    const float pz=(planePoint->z)-start->z;
    const float dx=(end->x)-start->x;
    const float pc_dx=static_cast<float>(dx);
    const float dy=(end->y)-start->y,dz=(end->z)-start->z;
    const float pc_denominator=(dz*normal->z+dy*normal->y)+dx*normal->x;
    const float denominator=static_cast<float>(pc_denominator);
    const float magnitude=pc_denominator<0.0f?-denominator:denominator;
    if(magnitude<=9.999999974752427e-7f)return false;
    const float pc_parameter=((pz*normal->z+py*normal->y)+px*normal->x)/denominator;
    const float parameter=static_cast<float>(pc_parameter);
    if(!(pc_parameter>=0.0f) || !(parameter<=1.0f))return false;
    intersection->x=pc_dx;
    intersection->y=end->y-start->y;
    intersection->z=end->z-start->z;
    intersection->x=static_cast<float>((parameter)*intersection->x+start->x);
    intersection->y=static_cast<float>((parameter)*intersection->y+start->y);
    intersection->z=static_cast<float>((parameter)*intersection->z+start->z);
    return true;
}
#pragma optimize("", on)


int PcTriangleTurnNonpositive(const bVector2* const* points,int first,int middle,int third)
{
    const bVector2* c = points[third];
    const bVector2* b = points[middle];
    const bVector2* a = points[first];
    return (c->y-b->y)*(a->x-b->x) - (a->y-b->y)*(c->x-b->x) <= 0.0f;
}

// Mutable PC data at 0x00903658; initial bytes CD CC 8C 3F.
float pcXYInterpolationScale = 1.100000023841858f;


#pragma optimize("y", off)
bVector3* PcBlendXYKeepFirstZ(bVector3* destination,const bVector3* first,const bVector3* second)
{
    const float x=(static_cast<float>(first->x)-second->x)*pcXYInterpolationScale+second->x;
    const float y=(static_cast<float>(first->y)-second->y)*pcXYInterpolationScale+second->y;
    const float z=first->z;
    destination->x=static_cast<float>(x);destination->y=static_cast<float>(y);destination->z=z;return destination;
}
#pragma optimize("", on)


void PcAccumulateMatrixXY(bMatrix4* destination,const bMatrix4* source,float scale)
{
    destination->v0.x=scale*source->v0.x+destination->v0.x;
    destination->v0.y=scale*source->v0.y+destination->v0.y;
    destination->v1.x=scale*source->v1.x+destination->v1.x;
    destination->v1.y=scale*source->v1.y+destination->v1.y;
    destination->v2.x=scale*source->v2.x+destination->v2.x;
    destination->v2.y=scale*source->v2.y+destination->v2.y;
    destination->v3.x=scale*source->v3.x+destination->v3.x;
    destination->v3.y=scale*source->v3.y+destination->v3.y;
}


void PcAccumulateScaledVector4(bVector4* destination,const bVector4* source,float scale)
{
    destination->x=scale*source->x+destination->x;
    destination->y=scale*source->y+destination->y;
    destination->z=scale*source->z+destination->z;
    destination->w=scale*source->w+destination->w;
}


float PcEvaluateUnitCubic(float parameter,const bVector4* coefficients)
{
    const float value=(((parameter)*coefficients->w+coefficients->z)*parameter+coefficients->y)*parameter+coefficients->x;
    parameter = value;
    const float upper = value < 1.0f ? parameter : 1.0f;
    return PcScalarMaximum(0.0f, upper);
}


void PcInterpolateVector3DestinationFirst(bVector3* destination,float fraction,const bVector3* first,const bVector3* second)
{
    destination->x=static_cast<float>((static_cast<long double>(second->x)-first->x)*fraction+first->x);
    destination->y=static_cast<float>((static_cast<long double>(second->y)-first->y)*fraction+first->y);
    destination->z=static_cast<float>((static_cast<long double>(second->z)-first->z)*fraction+first->z);
}


void PcInterpolateFloatReferences(float* destination,float fraction,const float* first,const float* second)
{ *destination=static_cast<float>((static_cast<float>(*second)-*first)*fraction+*first); }


bQuaternion* PcPackedQuaternion::Expand(bQuaternion* destination) const
{
    destination->x=static_cast<float>(static_cast<float>(x)*3.0518509447574615e-5f);
    destination->y=static_cast<float>(static_cast<float>(y)*3.0518509447574615e-5f);
    destination->z=static_cast<float>(static_cast<float>(z)*3.0518509447574615e-5f);
    destination->w=static_cast<float>(static_cast<float>(w)*3.0518509447574615e-5f);
    return destination;
}

// R26 native 0045C800..0045C80F.
int PcRadiansToFixedAngle(float radians)
{
    return static_cast<int>(static_cast<long long>(static_cast<float>(radians) * 10430.3779296875f));
}

// R26 native 0045C810..0045C824.
float PcFixedAngleToRadians(unsigned short angle)
{
    return static_cast<float>(static_cast<float>(angle) * 0.0000958738019107840955257415771484375f);
}

// R26 native 0045C830..0045C83F.
int PcMultiplyFixed16(int first, int second)
{
    return static_cast<int>((static_cast<long long>(first) * second) >> 16);
}

// R26 native 004623C0..004623D8.
unsigned short PcArcCosFixedAngle(float value)
{
    return static_cast<unsigned short>(0x4000 - bASin(value));
}

// R26 native 004623E0..00462419.
int PcCosFixed16(unsigned short angle)
{
    const unsigned short shifted = static_cast<unsigned short>(angle + 0x4000u);
    const short* entry = bSinTable + (shifted >> 7);
    const int first = static_cast<int>(entry[0]) * 2;
    const int second = static_cast<int>(entry[1]) * 2;
    const int fraction = static_cast<int>(shifted & 0x7Fu) << 9;
    return first + (((second - first) * fraction) >> 16);
}


bBitTable::bBitTable(void* memory,int bits)
{
    NumBits = bits;
    Bits = static_cast<unsigned char*>(memory);
    std::memset(Bits,0,static_cast<std::size_t>(bits >> 3));
}
