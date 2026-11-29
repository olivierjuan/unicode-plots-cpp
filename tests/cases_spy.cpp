#include "cases.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

#include "unicodeplots/interface.hpp"

namespace refcases {
namespace {

using namespace unicodeplots;

// ---------------------------------------------------------------------------
// Julia `Random` primitives needed by `_stable_sprand` (StableRNG(1337)).
// ---------------------------------------------------------------------------

constexpr double ZIGGURAT_EXP_R = 7.6971174701310497140446280481;

// Ziggurat tables for `randexp` (Random.jl), 0-based.
constexpr std::uint64_t KE[256] = {
    0x000e290a13924be3ULL,0x0000000000000000ULL,0x0009beadebce18bfULL,0x000c377ac71f9e08ULL,
    0x000d4ddb99075857ULL,0x000de893fb8ca23eULL,0x000e4a8e87c4328dULL,0x000e8dff16ae1cb9ULL,
    0x000ebf2deab58c59ULL,0x000ee49a6e8b9638ULL,0x000f0204efd64ee4ULL,0x000f19bdb8ea3c1bULL,
    0x000f2d458bbe5bd1ULL,0x000f3da104b78236ULL,0x000f4b86d784571fULL,0x000f577ad8a7784fULL,
    0x000f61de83da32abULL,0x000f6afb7843cce7ULL,0x000f730a57372b44ULL,0x000f7a37651b0e68ULL,
    0x000f80a5bb6eea52ULL,0x000f867189d3cb5bULL,0x000f8bb1b4f8fbbdULL,0x000f9079062292b8ULL,
    0x000f94d70ca8d43aULL,0x000f98d8c7dcaa99ULL,0x000f9c8928abe083ULL,0x000f9ff175b734a6ULL,
    0x000fa319996bc47dULL,0x000fa6085f8e9d07ULL,0x000fa8c3a62e1991ULL,0x000fab5084e1f660ULL,
    0x000fadb36c84cccbULL,0x000faff041086846ULL,0x000fb20a6ea22bb9ULL,0x000fb404fb42cb3cULL,
    0x000fb5e295158173ULL,0x000fb7a59e99727aULL,0x000fb95038c8789dULL,0x000fbae44ba684ebULL,
    0x000fbc638d822e60ULL,0x000fbdcf89209ffaULL,0x000fbf29a303cfc5ULL,0x000fc0731df1089cULL,
    0x000fc1ad1ed6c8b1ULL,0x000fc2d8b02b5c89ULL,0x000fc3f6c4d92131ULL,0x000fc5083ac9ba7dULL,
    0x000fc60ddd1e9cd6ULL,0x000fc7086622e825ULL,0x000fc7f881009f0bULL,0x000fc8decb41ac70ULL,
    0x000fc9bbd623d7ecULL,0x000fca9027c5b26dULL,0x000fcb5c3c319c49ULL,0x000fcc20864b4449ULL,
    0x000fccdd70a35d40ULL,0x000fcd935e34bf80ULL,0x000fce42ab0db8bdULL,0x000fceebace7ec01ULL,
    0x000fcf8eb3b0d0e7ULL,0x000fd02c0a049b60ULL,0x000fd0c3f59d199cULL,0x000fd156b7b5e27eULL,
    0x000fd1e48d670341ULL,0x000fd26daff73551ULL,0x000fd2f2552684beULL,0x000fd372af7233c1ULL,
    0x000fd3eeee528f62ULL,0x000fd4673e73543aULL,0x000fd4dbc9e72ff7ULL,0x000fd54cb856dc2cULL,
    0x000fd5ba2f2c4119ULL,0x000fd62451ba02c2ULL,0x000fd68b415fcff4ULL,0x000fd6ef1dabc160ULL,
    0x000fd75004790eb6ULL,0x000fd7ae120c583fULL,0x000fd809612dbd09ULL,0x000fd8620b40effaULL,
    0x000fd8b8285b78fdULL,0x000fd90bcf594b1dULL,0x000fd95d15efd425ULL,0x000fd9ac10bfa70cULL,
    0x000fd9f8d364df06ULL,0x000fda437086566bULL,0x000fda8bf9e3c9feULL,0x000fdad28062fed5ULL,
    0x000fdb17141bff2cULL,0x000fdb59c4648085ULL,0x000fdb9a9fda83ccULL,0x000fdbd9b46e3ed4ULL,
    0x000fdc170f6b5d04ULL,0x000fdc52bd81a3fbULL,0x000fdc8ccacd07baULL,0x000fdcc542dd3902ULL,
    0x000fdcfc30bcb793ULL,0x000fdd319ef77143ULL,0x000fdd6597a0f60bULL,0x000fdd98245a48a2ULL,
    0x000fddc94e575271ULL,0x000fddf91e64014fULL,0x000fde279ce914caULL,0x000fde54d1f0a06aULL,
    0x000fde80c52a47cfULL,0x000fdeab7def394eULL,0x000fded50345eb35ULL,0x000fdefd5be59fa0ULL,
    0x000fdf248e39b26fULL,0x000fdf4aa064b4afULL,0x000fdf6f98435894ULL,0x000fdf937b6f30baULL,
    0x000fdfb64f414571ULL,0x000fdfd818d48262ULL,0x000fdff8dd07fed8ULL,0x000fe018a08122c4ULL,
    0x000fe03767adaa59ULL,0x000fe05536c58a13ULL,0x000fe07211ccb4c5ULL,0x000fe08dfc94c532ULL,
    0x000fe0a8fabe8ca1ULL,0x000fe0c30fbb87a5ULL,0x000fe0dc3ecf3a5aULL,0x000fe0f48b107521ULL,
    0x000fe10bf76a82efULL,0x000fe122869e41ffULL,0x000fe1383b4327e1ULL,0x000fe14d17c83187ULL,
    0x000fe1611e74c023ULL,0x000fe1745169635aULL,0x000fe186b2a09176ULL,0x000fe19843ef4e07ULL,
    0x000fe1a90705bf63ULL,0x000fe1b8fd6fb37cULL,0x000fe1c828951443ULL,0x000fe1d689ba4bfdULL,
    0x000fe1e4220099a4ULL,0x000fe1f0f26655a0ULL,0x000fe1fcfbc726d4ULL,0x000fe2083edc2830ULL,
    0x000fe212bc3bfeb4ULL,0x000fe21c745adfe3ULL,0x000fe225678a8895ULL,0x000fe22d95fa23f4ULL,
    0x000fe234ffb62282ULL,0x000fe23ba4a800d9ULL,0x000fe2418495fddcULL,0x000fe2469f22bffbULL,
    0x000fe24af3cce90dULL,0x000fe24e81ee9858ULL,0x000fe25148bcda19ULL,0x000fe253474703feULL,
    0x000fe2547c75fdc6ULL,0x000fe254e70b754fULL,0x000fe25485a0fd1aULL,0x000fe25356a71450ULL,
    0x000fe2515864173aULL,0x000fe24e88f316f1ULL,0x000fe24ae64296faULL,0x000fe2466e132f60ULL,
    0x000fe2411df611bdULL,0x000fe23af34b6f73ULL,0x000fe233eb40bf41ULL,0x000fe22c02cee01bULL,
    0x000fe22336b81710ULL,0x000fe2198385e5ccULL,0x000fe20ee586b707ULL,0x000fe20358cb5dfbULL,
    0x000fe1f6d92465b1ULL,0x000fe1e9621f2c9eULL,0x000fe1daef02c8daULL,0x000fe1cb7accb0a6ULL,
    0x000fe1bb002d22c9ULL,0x000fe1a9798349b8ULL,0x000fe196e0d9140cULL,0x000fe1832fdebc44ULL,
    0x000fe16e5fe5f931ULL,0x000fe15869dccfcfULL,0x000fe1414647fe78ULL,0x000fe128ed3cf8b2ULL,
    0x000fe10f565b69cfULL,0x000fe0f478c633abULL,0x000fe0d84b1bdd9eULL,0x000fe0bac36e6688ULL,
    0x000fe09bd73a6b5bULL,0x000fe07b7b5d920aULL,0x000fe059a40c26d2ULL,0x000fe03644c5d7f8ULL,
    0x000fe011504979b2ULL,0x000fdfeab887b95cULL,0x000fdfc26e94a447ULL,0x000fdf986297e305ULL,
    0x000fdf6c83bb8663ULL,0x000fdf3ec0193eedULL,0x000fdf0f04a5d30aULL,0x000fdedd3d1aa204ULL,
    0x000fdea953dcfc13ULL,0x000fde7331e3100dULL,0x000fde3abe9626f2ULL,0x000fddffdfb1dbd5ULL,
    0x000fddc2791ff351ULL,0x000fdd826cd068c6ULL,0x000fdd3f9a8d3856ULL,0x000fdcf9dfc95b0cULL,
    0x000fdcb1176a55feULL,0x000fdc65198ba50bULL,0x000fdc15bb3b2daaULL,0x000fdbc2ce2dc4aeULL,
    0x000fdb6c206aaacaULL,0x000fdb117becb4a1ULL,0x000fdab2a6379bf0ULL,0x000fda4f5fdfb4e9ULL,
    0x000fd9e76401f3a3ULL,0x000fd97a67a9ce1fULL,0x000fd90819221429ULL,0x000fd8901f2d4b02ULL,
    0x000fd812182170e1ULL,0x000fd78d98e23cd3ULL,0x000fd7022bb3f082ULL,0x000fd66f4edf96b9ULL,
    0x000fd5d473200305ULL,0x000fd530f9ccff94ULL,0x000fd48432b7b351ULL,0x000fd3cd59a8469eULL,
    0x000fd30b9368f90aULL,0x000fd23dea45f500ULL,0x000fd16349e2e04aULL,0x000fd07a7a3ef98aULL,
    0x000fcf8219b5df05ULL,0x000fce7895bcfcdeULL,0x000fcd5c220ad5e2ULL,0x000fcc2aadbc17dcULL,
    0x000fcae1d5e81fbcULL,0x000fc97ed4e778f9ULL,0x000fc7fe6d4d720eULL,0x000fc65ccf39c2fcULL,
    0x000fc4957623cb03ULL,0x000fc2a2fc826dc7ULL,0x000fc07ee19b01cdULL,0x000fbe213c1cf493ULL,
    0x000fbb8051ac1566ULL,0x000fb890078d120eULL,0x000fb5411a5b9a95ULL,0x000fb18000547133ULL,
    0x000fad334827f1e2ULL,0x000fa839276708b9ULL,0x000fa263b32e37edULL,0x000f9b72d1c52cd1ULL,
    0x000f930a1a281a05ULL,0x000f889f023d820aULL,0x000f7b577d2be5f3ULL,0x000f69c650c40a8fULL,
    0x000f51530f0916d8ULL,0x000f2cb0e3c5933eULL,0x000eeefb15d605d8ULL,0x000e6da6ecf27460ULL,
};

constexpr double WE[256] = {
    1.93114801264183660e-15,1.41780284879108287e-17,2.32788249933824476e-17,3.04878302470643203e-17,
    3.66656977144748783e-17,4.21793021892897326e-17,4.72225615568627639e-17,5.19119154462178790e-17,
    5.63234710839550468e-17,6.05100826064276466e-17,6.45101650967275056e-17,6.83526468037005407e-17,
    7.20599395746890498e-17,7.56498155373929810e-17,7.91366439619510646e-17,8.25322355635189286e-17,
    8.58464361688505126e-17,8.90875548656474283e-17,9.22626796296637186e-17,9.53779145052927188e-17,
    9.84385608745592569e-17,1.01449258090062940e-16,1.04414094055853435e-16,1.07336693234363844e-16,
    1.10220287456701894e-16,1.13067773464793343e-16,1.15881760097055332e-16,1.18664607304178862e-16,
    1.21418458656943591e-16,1.24145268623263870e-16,1.26846825606061530e-16,1.29524771519122842e-16,
    1.32180618515388105e-16,1.34815763357454445e-16,1.37431499823676249e-16,1.40029029468078592e-16,
    1.42609470993212868e-16,1.45173868448292967e-16,1.47723198427635840e-16,1.50258376414474562e-16,
    1.52780262391016516e-16,1.55289665815956962e-16,1.57787350054595811e-16,1.60274036333509089e-16,
    1.62750407280835244e-16,1.65217110104200763e-16,1.67674759450782788e-16,1.70123939987706463e-16,
    1.72565208735682260e-16,1.74999097184323650e-16,1.77426113213805046e-16,1.79846742844307141e-16,
    1.82261451831958183e-16,1.84670687127635762e-16,1.87074878212982579e-16,1.89474438326258991e-16,
    1.91869765589159946e-16,1.94261244044430424e-16,1.96649244612990227e-16,1.99034125978301438e-16,
    2.01416235404858986e-16,2.03795909496938816e-16,2.06173474903084391e-16,2.08549248971237711e-16,
    2.10923540358915281e-16,2.13296649602382940e-16,2.15668869648389700e-16,2.18040486351670095e-16,
    2.20411778941115622e-16,2.22783020457239500e-16,2.25154478163313498e-16,2.27526413932336941e-16,
    2.29899084611801860e-16,2.32272742368043662e-16,2.34647635011809158e-16,2.37024006306533887e-16,
    2.39402096260693032e-16,2.41782141405477104e-16,2.44164375058941230e-16,2.46549027577683039e-16,
    2.48936326597022505e-16,2.51326497260579703e-16,2.53719762440079508e-16,2.56116342946149876e-16,
    2.58516457730823910e-16,2.60920324082405769e-16,2.63328157813314516e-16,2.65740173441476178e-16,
    2.68156584365799887e-16,2.70577603036235092e-16,2.73003441118879554e-16,2.75434309656576193e-16,
    2.77870419225412784e-16,2.80311980087514308e-16,2.82759202340497038e-16,2.85212296063933089e-16,
    2.87671471463158036e-16,2.90136939010737537e-16,2.92608909585895144e-16,2.95087594612190327e-16,
    2.97573206193725213e-16,3.00065957250147390e-16,3.02566061650707885e-16,3.05073734347625110e-16,
    3.07589191508999387e-16,3.10112650651515430e-16,3.12644330773167501e-16,3.15184452486235228e-16,
    3.17733238150736830e-16,3.20290912008583347e-16,3.22857700318655732e-16,3.25433831493026100e-16,
    3.28019536234543590e-16,3.30615047676007382e-16,3.33220601521148413e-16,3.35836436187645773e-16,
    3.38462792952404453e-16,3.41099916099325966e-16,3.43748053069806331e-16,3.46407454616201674e-16,
    3.49078374958506795e-16,3.51761071944498276e-16,3.54455807213601298e-16,3.57162846364746524e-16,
    3.59882459128492744e-16,3.62614919543700312e-16,3.65360506139050453e-16,3.68119502119717566e-16,
    3.70892195559513892e-16,3.73678879598838537e-16,3.76479852648778410e-16,3.79295418601723344e-16,
    3.82125887048875307e-16,3.84971573505048764e-16,3.87832799641179884e-16,3.90709893524981826e-16,
    3.93603189870207476e-16,3.96513030295003809e-16,3.99439763589868416e-16,4.02383745995746934e-16,
    4.05345341492839658e-16,4.08324922100717755e-16,4.11322868190383575e-16,4.14339568808947407e-16,
    4.17375422017631944e-16,4.20430835243858558e-16,4.23506225648215183e-16,4.26602020507155817e-16,
    4.29718657612332663e-16,4.32856585687520945e-16,4.36016264824156805e-16,4.39198166936574146e-16,
    4.42402776238099188e-16,4.45630589739236109e-16,4.48882117769261718e-16,4.52157884522634748e-16,
    4.55458428631724207e-16,4.58784303767462271e-16,4.62136079269642664e-16,4.65514340808706923e-16,
    4.68919691080991572e-16,4.72352750539554799e-16,4.75814158162855340e-16,4.79304572263724704e-16,
    4.82824671341258655e-16,4.86375154978451191e-16,4.89956744788614043e-16,4.93570185413857748e-16,
    4.97216245579170344e-16,5.00895719205911408e-16,5.04609426588843403e-16,5.08358215641162445e-16,
    5.12142963212354152e-16,5.15964576484106179e-16,5.19823994449949383e-16,5.23722189484784844e-16,
    5.27660169010988565e-16,5.31638977268369024e-16,5.35659697195905033e-16,5.39723452433897787e-16,
    5.43831409455963700e-16,5.47984779841162965e-16,5.52184822697523425e-16,5.56432847249287216e-16,
    5.60730215601396693e-16,5.65078345696050637e-16,5.69478714477634818e-16,5.73932861283963536e-16,
    5.78442391483599120e-16,5.83008980381058637e-16,5.87634377414005727e-16,5.92320410669093137e-16,
    5.97068991746009055e-16,6.01882121002523628e-16,6.06761893217000683e-16,6.11710503708972175e-16,
    6.16730254963062001e-16,6.21823563806853269e-16,6.26992969199332624e-16,6.32241140693421147e-16,
    6.37570887643942623e-16,6.42985169241359472e-16,6.48487105461890328e-16,6.54079989036448088e-16,
    6.59767298554456630e-16,6.65552712834334282e-16,6.71440126710648815e-16,6.77433668409101032e-16,
    6.83537718705127399e-16,6.89756932090684778e-16,6.96096260207488457e-16,7.02560977844595884e-16,
    7.09156711844958373e-16,7.15889473320855308e-16,7.22765693643812119e-16,7.29792264752908509e-16,
    7.36976584419124264e-16,7.44326607216041458e-16,7.51850902083251306e-16,7.59558717533774877e-16,
    7.67460055757842737e-16,7.75565757121579058e-16,7.83887596862285773e-16,7.92438396157354999e-16,
    8.01232150211308338e-16,8.10284176591314635e-16,8.19611287780612502e-16,8.29231992858180916e-16,
    8.39166734414679785e-16,8.49438168364877010e-16,8.60071496333494140e-16,8.71094862938790402e-16,
    8.82539833807213981e-16,8.94441974851986457e-16,9.06841559713166896e-16,9.19784440981186494e-16,
    9.33323132942295156e-16,9.47518170652498405e-16,9.62439834565847587e-16,9.78170365478441980e-16,
    9.94806847238387951e-16,1.01246501442883194e-15,1.03128436577561659e-15,1.05143516040445497e-15,
    1.07312819542240432e-15,1.09662880685174078e-15,1.12227749093503192e-15,1.15052129630066634e-15,
    1.18196352833042060e-15,1.21744628323618153e-15,1.25819580697551141e-15,1.30609841071280816e-15,
    1.36427861580578573e-15,1.43848899321787231e-15,1.54121907000641935e-15,1.70910340771680548e-15,
};

constexpr double FE[256] = {
    1.00000000000000000e+00,9.38143680862174700e-01,9.00469929925746482e-01,8.71704332381203595e-01,
    8.47785500623989607e-01,8.26993296643050324e-01,8.08421651523008378e-01,7.91527636972495618e-01,
    7.75956852040115552e-01,7.61463388849896283e-01,7.47868621985195103e-01,7.35038092431423484e-01,
    7.22867659593572021e-01,7.11274760805076012e-01,7.00192655082788162e-01,6.89566496117077987e-01,
    6.79350572264765362e-01,6.69506316731924733e-01,6.60000841078999700e-01,6.50805833414571100e-01,
    6.41896716427266090e-01,6.33251994214366065e-01,6.24852738703665977e-01,6.16682180915207656e-01,
    6.08725382079622013e-01,6.00968966365232227e-01,5.93400901691733429e-01,5.86010318477268033e-01,
    5.78787358602845026e-01,5.71723048664825817e-01,5.64809192912400171e-01,5.58038282262587448e-01,
    5.51403416540641289e-01,5.44898237672439612e-01,5.38516872002861913e-01,5.32253880263043322e-01,
    5.26104213983619728e-01,5.20063177368233598e-01,5.14126393814748561e-01,5.08289776410642880e-01,
    5.02549501841347723e-01,4.96901987241549548e-01,4.91343869594032534e-01,4.85871987341884914e-01,
    4.80483363930454210e-01,4.75175193037377375e-01,4.69944825283959977e-01,4.64789756250426178e-01,
    4.59707615642137690e-01,4.54696157474615503e-01,4.49753251162754997e-01,4.44876873414548513e-01,
    4.40065100842353896e-01,4.35316103215636574e-01,4.30628137288458834e-01,4.25999541143034344e-01,
    4.21428728997616575e-01,4.16914186433002876e-01,4.12454465997161179e-01,4.08048183152032395e-01,
    4.03694012530530277e-01,3.99390684475231073e-01,3.95136981833290157e-01,3.90931736984797107e-01,
    3.86773829084137655e-01,3.82662181496009834e-01,3.78595759409580790e-01,3.74573567615902159e-01,
    3.70594648435146001e-01,3.66658079781514157e-01,3.62762973354817775e-01,3.58908472948749779e-01,
    3.55093752866787460e-01,3.51318016437483338e-01,3.47580494621636982e-01,3.43880444704502408e-01,
    3.40217149066780022e-01,3.36589914028677606e-01,3.32998068761808985e-01,3.29440964264136327e-01,
    3.25917972393556188e-01,3.22428484956089167e-01,3.18971912844957239e-01,3.15547685227128949e-01,
    3.12155248774179550e-01,3.08794066934560185e-01,3.05463619244590256e-01,3.02163400675693528e-01,
    2.98892921015581792e-01,2.95651704281261196e-01,2.92439288161892574e-01,2.89255223489677749e-01,
    2.86099073737076826e-01,2.82970414538780746e-01,2.79868833236972925e-01,2.76793928448517357e-01,
    2.73745309652802971e-01,2.70722596799060022e-01,2.67725419932044795e-01,2.64753418835062204e-01,
    2.61806242689362978e-01,2.58883549749016229e-01,2.55985007030415379e-01,2.53110290015629458e-01,
    2.50259082368862296e-01,2.47431075665327627e-01,2.44625969131892107e-01,2.41843469398877214e-01,
    2.39083290262449177e-01,2.36345152457059643e-01,2.33628783437433346e-01,2.30933917169627412e-01,
    2.28260293930716701e-01,2.25607660116684067e-01,2.22975768058120194e-01,2.20364375843359495e-01,
    2.17773247148700527e-01,2.15202151075378684e-01,2.12650861992978280e-01,2.10119159388988258e-01,
    2.07606827724222037e-01,2.05113656293837709e-01,2.02639439093709017e-01,2.00183974691911265e-01,
    1.97747066105098873e-01,1.95328520679563217e-01,1.92928149976771351e-01,1.90545769663195391e-01,
    1.88181199404254318e-01,1.85834262762197111e-01,1.83504787097767463e-01,1.81192603475496289e-01,
    1.78897546572478305e-01,1.76619454590494884e-01,1.74358169171353494e-01,1.72113535315320060e-01,
    1.69885401302527661e-01,1.67673618617250192e-01,1.65478041874936005e-01,1.63298528751901817e-01,
    1.61134939917592035e-01,1.58987138969314212e-01,1.56854992369365231e-01,1.54738369384468083e-01,
    1.52637142027442857e-01,1.50551185001039894e-01,1.48480375643866791e-01,1.46424593878344944e-01,
    1.44383722160634775e-01,1.42357645432472202e-01,1.40346251074862455e-01,1.38349428863580204e-01,
    1.36367070926428857e-01,1.34399071702213629e-01,1.32445327901387522e-01,1.30505738468330773e-01,
    1.28580204545228172e-01,1.26668629437510671e-01,1.24770918580830961e-01,1.22886979509545136e-01,
    1.21016721826674833e-01,1.19160057175327683e-01,1.17316899211555567e-01,1.15487163578633534e-01,
    1.13670767882744314e-01,1.11867631670056297e-01,1.10077676405185385e-01,1.08300825451033797e-01,
    1.06537004050001660e-01,1.04786139306570172e-01,1.03048160171257716e-01,1.01322997425953631e-01,
    9.96105836706371317e-02,9.79108533114921992e-02,9.62237425504327976e-02,9.45491893760558588e-02,
    9.28871335560435413e-02,9.12375166310401553e-02,8.96002819100328585e-02,8.79753744672702176e-02,
    8.63627411407569129e-02,8.47623305323681187e-02,8.31740930096323827e-02,8.15979807092374193e-02,
    8.00339475423199054e-02,7.84819492016064213e-02,7.69419431704805035e-02,7.54138887340584096e-02,
    7.38977469923647462e-02,7.23934808757087378e-02,7.09010551623718288e-02,6.94204364987287548e-02,
    6.79515934219366013e-02,6.64944963853397741e-02,6.50491177867537490e-02,6.36154319998073342e-02,
    6.21934154085409946e-02,6.07830464454796326e-02,5.93843056334202660e-02,5.79971756312006592e-02,
    5.66216412837428767e-02,5.52576896766970374e-02,5.39053101960460870e-02,5.25644945930716923e-02,
    5.12352370551262815e-02,4.99175342827063717e-02,4.86113855733794967e-02,4.73167929131815476e-02,
    4.60337610761751698e-02,4.47622977329432820e-02,4.35024135688881833e-02,4.22541224133162335e-02,
    4.10174413804148194e-02,3.97923910233741254e-02,3.85789955030748574e-02,3.73772827729593610e-02,
    3.61872847819314225e-02,3.50090376973974104e-02,3.38425821508743299e-02,3.26879635089595347e-02,
    3.15452321728936086e-02,3.04144439104666042e-02,2.92956602246373932e-02,2.81889487639786357e-02,
    2.70943837809557997e-02,2.60120466451342174e-02,2.49420264197317831e-02,2.38844205115581708e-02,
    2.28393354063852402e-02,2.18068875042835807e-02,2.07872040725781172e-02,1.97804243380097430e-02,
    1.87867007446960305e-02,1.78062004109113617e-02,1.68391068260399478e-02,1.58856218399731630e-02,
    1.49459680116911485e-02,1.40203914031819376e-02,1.31091649312549911e-02,1.22125924262553812e-02,
    1.13310135978345970e-02,1.04648101810299789e-02,9.61441364250220989e-03,8.78031498580897525e-03,
    7.96307743801704000e-03,7.16335318363498386e-03,6.38190593731917909e-03,5.61964220720548302e-03,
    4.87765598354239233e-03,4.15729512083379531e-03,3.46026477783690405e-03,2.78879879357407613e-03,
    2.14596774371890626e-03,1.53629978030157236e-03,9.67269282327174536e-04,4.54134353841496765e-04,
};

// 128-bit LCG `StableRNG`: state = state * 0x45a31efc5a35d971261fd0407a968add (mod 2^128).
class StableRng {
public:
    explicit StableRng(std::uint64_t seed) {
        const std::uint64_t st = (seed << 1) | 1ULL;
        s_[0] = std::uint32_t(st);
        s_[1] = std::uint32_t(st >> 32);
        s_[2] = 0;
        s_[3] = 0;
    }

    std::uint64_t next() {
        static constexpr std::uint32_t M[4] = {0x7a968addu, 0x261fd040u, 0x5a35d971u, 0x45a31efcu};
        std::uint32_t r[8] = {0, 0, 0, 0, 0, 0, 0, 0};
        for (int i = 0; i < 4; ++i) {
            std::uint64_t carry = 0;
            for (int j = 0; j < 4; ++j) {
                const std::uint64_t cur = std::uint64_t(s_[i]) * M[j] + r[i + j] + carry;
                r[i + j] = std::uint32_t(cur);
                carry = cur >> 32;
            }
            r[i + 4] = std::uint32_t(carry);
        }
        s_[0] = r[0];
        s_[1] = r[1];
        s_[2] = r[2];
        s_[3] = r[3];
        return (std::uint64_t(r[3]) << 32) | r[2];
    }

    // `rand(r, Float64)`
    double rand() { return double(next() & 0x000FFFFFFFFFFFFFULL) * 0x1p-52; }

private:
    std::uint32_t s_[4];
};

// `randexp(r)`
double randexp(StableRng& r) {
    for (;;) {
        const std::uint64_t ri = r.next() & 0x000FFFFFFFFFFFFFULL;
        const int idx = int(ri & 0xFF);
        const double x = double(ri) * WE[idx];
        if (ri < KE[idx]) return x;
        if (idx == 0) return ZIGGURAT_EXP_R - std::log(r.rand());
        if ((FE[idx - 1] - FE[idx]) * r.rand() + FE[idx] < std::exp(-x)) return x;
    }
}

// `randsubseq(r, n, p)`; `f` receives the 1-based indices.
template <class F>
void randsubseq(StableRng& r, std::size_t n, double p, F&& f) {
    if (p >= 1.0) {
        for (std::size_t i = 1; i <= n; ++i) f(i);
        return;
    }
    if (p <= 0.0) return;
    if (p > 0.15) {
        for (std::size_t i = 1; i <= n; ++i)
            if (r.rand() <= p) f(i);
    } else {
        const double L = -1.0 / std::log1p(-p);
        std::size_t i = 0;
        for (;;) {
            const double s = randexp(r) * L;
            if (s >= double(n - i)) return;
            i += std::size_t(std::ceil(s));
            f(i);
        }
    }
}

struct Sparse {
    int nrow = 0, ncol = 0;
    std::vector<int> rows, cols;
    std::vector<double> vals;
};

// `_stable_sprand(rng, m, n, d)` -> `sparse(I, J, V)` (CSC order: column, then row).
Sparse stable_sprand(StableRng& rng, int m, int n, double density) {
    const std::size_t mm = std::size_t(m);
    std::vector<std::pair<int, int>> ij;
    randsubseq(rng, std::size_t(m) * std::size_t(n), density, [&](std::size_t li) {
        const std::size_t j = (li - 1) / mm;
        const std::size_t i = (li - 1) % mm;
        ij.emplace_back(int(i) + 1, int(j) + 1);
    });
    std::vector<double> v;
    v.reserve(ij.size());
    for (std::size_t k = 0; k < ij.size(); ++k) v.push_back(rng.rand());
    std::vector<std::size_t> ord(ij.size());
    std::iota(ord.begin(), ord.end(), std::size_t(0));
    std::sort(ord.begin(), ord.end(), [&](std::size_t a, std::size_t b) {
        if (ij[a].second != ij[b].second) return ij[a].second < ij[b].second;
        return ij[a].first < ij[b].first;
    });
    Sparse s;
    // Julia's `sparse(I, J, V)` sizes the result to the largest stored index.
    s.nrow = 0;
    s.ncol = 0;
    for (const auto& p : ij) {
        s.nrow = std::max(s.nrow, p.first);
        s.ncol = std::max(s.ncol, p.second);
    }
    s.rows.reserve(ij.size());
    s.cols.reserve(ij.size());
    s.vals.reserve(ij.size());
    for (const std::size_t k : ord) {
        s.rows.push_back(ij[k].first);
        s.cols.push_back(ij[k].second);
        s.vals.push_back(v[k]);
    }
    return s;
}

SpyData to_spy_data(Sparse& s) {
    SpyData d;
    d.nrow = s.nrow;
    d.ncol = s.ncol;
    d.rows = std::move(s.rows);
    d.cols = std::move(s.cols);
    d.vals = std::move(s.vals);
    return d;
}

Options spy_opts() {
    Options o;
    o.yflip = true;  // Julia's `spy` default
    return o;
}

}  // namespace

void cases_spy(std::vector<Case>& out) {
    reg(out, "spy", "fix_aspect_ratio_80x80_", [](bool io_color) -> std::string {
        StableRng rng(1337);
        Sparse s = stable_sprand(rng, 80, 80, 0.15);
        Options o = spy_opts();
        o.fix_ar = true;
        Plot p = spy(to_spy_data(s), o, false);
        return show_plot(p, io_color);
    });

    reg(out, "spy", "default_0x0", [](bool io_color) -> std::string {
        StableRng rng(1337);
        Sparse s = stable_sprand(rng, 0, 0, 0.1);
        Options o = spy_opts();
        Plot p = spy(to_spy_data(s), o, false);
        return show_plot(p, io_color);
    });

    reg(out, "spy", "default_10x10", [](bool io_color) -> std::string {
        StableRng rng(1337);
        Sparse s = stable_sprand(rng, 10, 10, 0.15);
        Options o = spy_opts();
        Plot p = spy(to_spy_data(s), o, false);
        return show_plot(p, io_color);
    });

    reg(out, "spy", "default_10x15", [](bool io_color) -> std::string {
        StableRng rng(1337);
        Sparse s = stable_sprand(rng, 10, 15, 0.15);
        Options o = spy_opts();
        Plot p = spy(to_spy_data(s), o, false);
        return show_plot(p, io_color);
    });

    reg(out, "spy", "default_15x10", [](bool io_color) -> std::string {
        StableRng rng(1337);
        Sparse s = stable_sprand(rng, 15, 10, 0.15);
        Options o = spy_opts();
        Plot p = spy(to_spy_data(s), o, false);
        return show_plot(p, io_color);
    });

    reg(out, "spy", "default_2000x200", [](bool io_color) -> std::string {
        StableRng rng(1337);
        Sparse s = stable_sprand(rng, 2000, 200, 0.0001);
        Options o = spy_opts();
        Plot p = spy(to_spy_data(s), o, false);
        return show_plot(p, io_color);
    });

    reg(out, "spy", "default_200x2000", [](bool io_color) -> std::string {
        StableRng rng(1337);
        Sparse s = stable_sprand(rng, 200, 2000, 0.0001);
        Options o = spy_opts();
        Plot p = spy(to_spy_data(s), o, false);
        return show_plot(p, io_color);
    });

    reg(out, "spy", "default_200x200_normal", [](bool io_color) -> std::string {
        StableRng rng(1337);
        Sparse s = stable_sprand(rng, 200, 200, 0.001);
        Options o = spy_opts();
        Plot p = spy(to_spy_data(s), o, false);
        return show_plot(p, io_color);
    });

    reg(out, "spy", "default_200x200_normal_nocolor", [](bool io_color) -> std::string {
        StableRng rng(1337);
        Sparse s = stable_sprand(rng, 200, 200, 0.001);
        Options o = spy_opts();
        Plot p = spy(to_spy_data(s), o, false);
        return show_plot(p, false);
    });

    reg(out, "spy", "default_200x200_normal_small", [](bool io_color) -> std::string {
        StableRng rng(1337);
        Sparse s = stable_sprand(rng, 200, 200, 0.001);
        Options o = spy_opts();
        o.height_set = true;
        o.height = 5;
        Plot p = spy(to_spy_data(s), o, false);
        return show_plot(p, io_color);
    });

    reg(out, "spy", "default_200x200_normal_misshaped", [](bool io_color) -> std::string {
        StableRng rng(1337);
        Sparse s = stable_sprand(rng, 200, 200, 0.001);
        Options o = spy_opts();
        o.height_set = true;
        o.height = 5;
        o.width_set = true;
        o.width = 20;
        Plot p = spy(to_spy_data(s), o, false);
        return show_plot(p, io_color);
    });

    reg(out, "spy", "parameters_200x200_green", [](bool io_color) -> std::string {
        StableRng rng(1337);
        Sparse s = stable_sprand(rng, 200, 200, 0.001);
        Options o = spy_opts();
        o.color = ansi_color("green");
        Plot p = spy(to_spy_data(s), o, false);
        return show_plot(p, io_color);
    });

    reg(out, "spy", "parameters_200x200_green_nocolor", [](bool io_color) -> std::string {
        StableRng rng(1337);
        Sparse s = stable_sprand(rng, 200, 200, 0.001);
        Options o = spy_opts();
        o.color = ansi_color("green");
        Plot p = spy(to_spy_data(s), o, false);
        return show_plot(p, false);
    });

    reg(out, "spy", "parameters_200x200_dotcanvas", [](bool io_color) -> std::string {
        StableRng rng(1337);
        Sparse s = stable_sprand(rng, 200, 200, 0.001);
        Options o = spy_opts();
        o.title = "Custom Title";
        o.canvas = CanvasKind::Dot;
        o.border = BorderStyle::Ascii;
        Plot p = spy(to_spy_data(s), o, false);
        return show_plot(p, io_color);
    });

    reg(out, "spy", "parameters_200x200_zeros", [](bool io_color) -> std::string {
        StableRng rng(1337);
        Sparse s = stable_sprand(rng, 200, 200, 0.99);
        // `show_zeros = true`: the complement, in column-major order.
        Sparse z;
        z.nrow = s.nrow;
        z.ncol = s.ncol;
        std::vector<char> occupied(std::size_t(s.nrow) * std::size_t(s.ncol), 0);
        for (std::size_t k = 0; k < s.rows.size(); ++k)
            occupied[std::size_t(s.cols[k] - 1) * std::size_t(s.nrow) + std::size_t(s.rows[k] - 1)] = 1;
        for (int c = 1; c <= s.ncol; ++c) {
            for (int r = 1; r <= s.nrow; ++r) {
                if (occupied[std::size_t(c - 1) * std::size_t(s.nrow) + std::size_t(r - 1)]) continue;
                z.rows.push_back(r);
                z.cols.push_back(c);
                z.vals.push_back(0.0);
            }
        }
        Options o = spy_opts();
        o.compact_labels = true;
        Plot p = spy(to_spy_data(z), o, true);
        return show_plot(p, io_color);
    });

    // A = sparse([1, 4, 3, 5], [4, 7, 18, 9], [1, 2, -5, 3]) in CSC order.
    const auto flip = [](bool io_color, bool xflip, bool yflip) -> std::string {
        Sparse s;
        s.nrow = 5;
        s.ncol = 18;
        s.rows = {1, 4, 5, 3};
        s.cols = {4, 7, 9, 18};
        s.vals = {1.0, 2.0, 3.0, -5.0};
        Options o;
        o.xflip = xflip;
        o.yflip = yflip;
        Plot p = spy(to_spy_data(s), o, false);
        return show_plot(p, io_color);
    };

    reg(out, "spy", "flip_xflip-true_yflip-true",
        [flip](bool io_color) -> std::string { return flip(io_color, true, true); });
    reg(out, "spy", "flip_xflip-true_yflip-false",
        [flip](bool io_color) -> std::string { return flip(io_color, true, false); });
    reg(out, "spy", "flip_xflip-false_yflip-true",
        [flip](bool io_color) -> std::string { return flip(io_color, false, true); });
    reg(out, "spy", "flip_xflip-false_yflip-false",
        [flip](bool io_color) -> std::string { return flip(io_color, false, false); });
}

}  // namespace refcases