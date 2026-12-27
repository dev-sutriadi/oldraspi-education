/* Atomic number is the index plus one. Symbols also work without artwork. */
static const char *const atlas[][2]={
    {"H","Hidrogen"},{"He","Helium"},{"Li","Litium"},{"Be","Berilium"},{"B","Boron"},
    {"C","Karbon"},{"N","Nitrogen"},{"O","Oksigen"},{"F","Fluorin"},{"Ne","Neon"},
    {"Na","Natrium"},{"Mg","Magnesium"},{"Al","Aluminium"},{"Si","Silikon"},{"P","Fosfor"},
    {"S","Belerang"},{"Cl","Klorin"},{"Ar","Argon"},{"K","Kalium"},{"Ca","Kalsium"},
    {"Sc","Skandium"},{"Ti","Titanium"},{"V","Vanadium"},{"Cr","Kromium"},{"Mn","Mangan"},
    {"Fe","Besi"},{"Co","Kobalt"},{"Ni","Nikel"},{"Cu","Tembaga"},{"Zn","Seng"},
    {"Ga","Galium"},{"Ge","Germanium"},{"As","Arsen"},{"Se","Selenium"},{"Br","Bromin"},
    {"Kr","Kripton"},{"Rb","Rubidium"},{"Sr","Stronsium"},{"Y","Itrium"},{"Zr","Zirkonium"},
    {"Nb","Niobium"},{"Mo","Molibdenum"},{"Tc","Teknesium"},{"Ru","Rutenium"},{"Rh","Rodium"},
    {"Pd","Paladium"},{"Ag","Perak"},{"Cd","Kadmium"},{"In","Indium"},{"Sn","Timah"},
    {"Sb","Antimon"},{"Te","Telurium"},{"I","Iodin"},{"Xe","Xenon"},{"Cs","Sesium"},
    {"Ba","Barium"},{"La","Lantanum"},{"Ce","Serium"},{"Pr","Praseodimium"},{"Nd","Neodimium"},
    {"Pm","Prometium"},{"Sm","Samarium"},{"Eu","Europium"},{"Gd","Gadolinium"},{"Tb","Terbium"},
    {"Dy","Disprosium"},{"Ho","Holmium"},{"Er","Erbium"},{"Tm","Tulium"},{"Yb","Iterbium"},
    {"Lu","Lutesium"},{"Hf","Hafnium"},{"Ta","Tantalum"},{"W","Wolfram"},{"Re","Renium"},
    {"Os","Osmium"},{"Ir","Iridium"},{"Pt","Platina"},{"Au","Emas"},{"Hg","Raksa"},
    {"Tl","Talium"},{"Pb","Timbal"},{"Bi","Bismut"},{"Po","Polonium"},{"At","Astatin"},
    {"Rn","Radon"},{"Fr","Fransium"},{"Ra","Radium"},{"Ac","Aktinium"},{"Th","Torium"},
    {"Pa","Protaktinium"},{"U","Uranium"},{"Np","Neptunium"},{"Pu","Plutonium"},{"Am","Amerisium"},
    {"Cm","Kurium"},{"Bk","Berkelium"},{"Cf","Kalifornium"},{"Es","Einsteinium"},{"Fm","Fermium"},
    {"Md","Mendelevium"},{"No","Nobelium"},{"Lr","Lawrensium"},{"Rf","Ruterfordium"},{"Db","Dubnium"},
    {"Sg","Seaborgium"},{"Bh","Bohrium"},{"Hs","Hasium"},{"Mt","Meitnerium"},{"Ds","Darmstadtium"},
    {"Rg","Roentgenium"},{"Cn","Kopernisium"},{"Nh","Nihonium"},{"Fl","Flerovium"},{"Mc","Moskovium"},
    {"Lv","Livermorium"},{"Ts","Tenesin"},{"Og","Oganeson"}
};
_Static_assert(sizeof atlas/sizeof *atlas==ELEMENTS,"Incomplete atlas");
