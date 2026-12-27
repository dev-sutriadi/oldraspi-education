/* Teaching notes for the PubChem categories used in data.inc. See docs/kimia.md. */
static const char *const family_intro[FAMILIES][3]={
    [ALKALI]={
        "Logam alkali berada di golongan 1. Setiap atom netralnya punya satu elektron terluar.",
        "Elektron ini mudah lepas. Setelah kehilangan satu elektron, atom menjadi ion bermuatan +1.",
        "Hidrogen juga punya satu elektron, tetapi pada kondisi biasa berupa gas nonlogam."
    },
    [ALKALINE]={
        "Logam alkali tanah menempati golongan 2. Atom netralnya punya dua elektron terluar.",
        "Kedua elektron ini dapat lepas sehingga terbentuk ion bermuatan +2.",
        "Contohnya, dalam kalsium klorida, satu ion Ca²⁺ mengimbangi dua ion Cl⁻."
    },
    [TRANSITION]={
        "Tabel ini mengikuti PubChem dan menandai logam blok d di bagian tengah tabel.",
        "Menurut IUPAC, subkulit d pada atom atau salah satu kationnya harus belum penuh.",
        "Kedua cara ini berbeda untuk beberapa unsur. Bandingkan besi (Fe) dan seng (Zn)."
    },
    [POST_TRANSITION]={
        "Kategori ini mencakup logam di blok p, di sebelah kanan blok logam transisi.",
        "Aluminium dan timah, misalnya, berkilau dan dapat menghantarkan listrik.",
        "Nama ini mencakup beberapa golongan. Batasnya bisa berbeda di tabel lain."
    },
    [METALLOID]={
        "Metaloid memadukan ciri logam dan nonlogam di sekitar batas kedua wilayah tabel.",
        "Silikon tampak mengilap seperti logam, tetapi rapuh dan bersifat semikonduktor.",
        "Tidak ada satu jumlah elektron terluar yang menentukan semua metaloid."
    },
    [NONMETAL]={
        "Banyak nonlogam berbagi elektron dalam ikatan kovalen dan kurang menghantarkan listrik.",
        "Di sini halogen dan gas mulia mendapat warna sendiri walau banyak yang juga nonlogam.",
        "Hidrogen termasuk di sini karena sifat kimianya berbeda dari logam golongan 1."
    },
    [HALOGEN]={
        "Halogen menempati golongan 17. Atom netralnya punya tujuh elektron terluar.",
        "Untuk mencapai delapan, atom seperti klorin dapat menerima satu elektron.",
        "Dalam garam dapur, klorin hadir sebagai ion klorida (Cl⁻) bersama ion natrium (Na⁺)."
    },
    [NOBLE]={
        "Unsur golongan 18 mempunyai susunan elektron terluar yang stabil.",
        "Kulit pertama helium penuh dengan dua elektron. Pada neon, kulit kedua berisi delapan.",
        "Gas mulia umumnya sukar bereaksi. Beberapa, seperti xenon, dapat membentuk senyawa."
    },
    [LANTHANIDE]={
        "Lantanida adalah deret 15 unsur dari lantanum (57) sampai lutesium (71) di periode 6.",
        "Sepanjang deret ini, elektron berangsur mengisi subkulit 4f di bagian dalam atom.",
        "Sifat kimia banyak anggotanya mirip. Banyak lantanida membentuk ion bermuatan +3."
    },
    [ACTINIDE]={
        "Aktinida adalah deret 15 unsur dari aktinium (89) sampai lawrensium (103) di periode 7.",
        "Pengisian subkulit 5f menjadi ciri deret ini. Bilangan oksidasinya dapat beragam.",
        "Semua aktinida radioaktif. Letaknya di bawah tabel utama menghemat ruang."
    }
};

/* Each explanation is paired with the selected atom's own position and shell counts. */
static const char *member_reason(int z){
    const Element *e=&chemistry[z];
    switch(e->family){
    case TRANSITION:
        if(z==112)return "PubChem memakai posisi blok d. Sifat unsur superberat ini masih diteliti.";
        if(e->col==12)return "PubChem memakai posisi blok d. Pada atom dan ion +2, subkulit d penuh.";
        if(z==29||z==47||z==79)return "Subkulit d atomnya penuh, tetapi dapat menjadi tidak penuh pada kation.";
        if(z==46)return "Subkulit 4d atomnya penuh. Pada ion Pd²⁺, subkulit itu berisi delapan elektron.";
        if(z>=104)return "Posisinya di blok d menentukan warna. Data unsur superberat masih terbatas.";
        return "Subkulit d atomnya belum penuh. Subkulit d dapat menampung 10 elektron.";
    case POST_TRANSITION:
        if(z>=113)return "Posisinya di blok p menjadi acuan. Sifat logamnya masih berupa prediksi.";
        return "Unsur ini bersifat logam. Elektron terluarnya menempati subkulit s dan p.";
    case METALLOID:
        if(z==84)return "PubChem menyebut Po metaloid. Beberapa tabel lain menggolongkannya sebagai logam.";
        if(z==14||z==32)return "Unsur ini rapuh dan bersifat semikonduktor meski permukaannya mengilap.";
        return "Letaknya di batas logam dan nonlogam. Sifatnya memadukan ciri keduanya.";
    case NONMETAL:
        if(z==1)return "Hidrogen membentuk molekul H₂. Satu elektron saja tidak menjadikannya logam alkali.";
        if(z==6)return "Karbon membentuk ikatan kovalen. Grafit dapat menghantarkan listrik meski nonlogam.";
        if(z==7||z==8)return "Dua atomnya dapat berbagi elektron untuk membentuk molekul gas.";
        return "Unsur ini dapat berbagi elektron dengan nonlogam lain dalam ikatan kovalen.";
    case HALOGEN:
        if(z==117)return "Posisi golongan 17 dan konfigurasi prediksi menjadi acuan. Sifatnya belum pasti.";
        return "Dengan menerima satu elektron, jumlah elektron terluarnya menjadi delapan.";
    case NOBLE:
        if(z==2)return "Kulit pertama hanya muat dua elektron. Keduanya sudah terisi pada helium.";
        if(z==118)return "Golongan 18 dan konfigurasi prediksi menjadi acuan. Wujudnya belum diketahui.";
        return "Delapan elektron terluarnya mengisi penuh subkulit s dan p pada kulit terluar.";
    case LANTHANIDE:
        if(z==57)return "Lantanum mengawali deret ini. Subkulit 4f atom netralnya masih kosong.";
        return "Nomor atomnya berada dalam deret 57–71. Lihat isian 4f pada konfigurasinya.";
    case ACTINIDE:
        if(z==89||z==90)return "Unsur awal deret ini termasuk aktinida meskipun subkulit 5f masih kosong.";
        return "Nomor atomnya berada dalam deret 89–103. Perhatikan isian subkulit 5f.";
    }
    return "";
}
