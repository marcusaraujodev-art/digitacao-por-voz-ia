// 17_bandeiras.h: bandeiras dos idiomas (desenhos SVG)
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// Flags: FlowVoice's simplified ones (Windows draws no flag emoji), as SVG
// for Direct2D's own SVG renderer (Windows 10 1703 and later)

// FlowVoice's simplified flags (Flag.svelte), and the same kind for the other speech
// languages, as SVG (made by make-flags.py).
constexpr std::pair<const char*, const char*> kFlagCountry[] = {
    {"en", "us"},
    {"pt", "br"},
    {"es", "es"},
    {"fr", "fr"},
    {"de", "de"},
    {"it", "it"},
    {"ja", "jp"},
    {"zh", "cn"},
    {"ko", "kr"},
    {"ru", "ru"},
    {"nl", "nl"},
    {"pl", "pl"},
    {"uk", "ua"},
    {"tr", "tr"},
    {"ar", "sa"},
    {"he", "il"},
    {"fa", "ir"},
    {"hi", "in"},
    {"bn", "bd"},
    {"ur", "pk"},
    {"id", "id"},
    {"ms", "my"},
    {"vi", "vn"},
    {"th", "th"},
    {"sv", "se"},
    {"da", "dk"},
    {"no", "no"},
    {"nb", "no"},
    {"nn", "no"},
    {"fi", "fi"},
    {"cs", "cz"},
    {"el", "gr"},
    {"ro", "ro"},
    {"hu", "hu"},
    {"ca", "ct"},
    {"fil", "ph"},
    {"tl", "ph"},
    {"bg", "bg"},
    {"hr", "hr"},
    {"sr", "rs"},
    {"sk", "sk"},
    {"sl", "si"},
    {"af", "za"},
    {"am", "et"},
    {"as", "in"},
    {"az", "az"},
    {"ba", "ru"},
    {"be", "by"},
    {"br", "bzh"},
    {"bs", "ba"},
    {"cy", "wls"},
    {"et", "ee"},
    {"eu", "eus"},
    {"fo", "fo"},
    {"gl", "gal"},
    {"gu", "in"},
    {"ha", "ng"},
    {"haw", "hawaii"},
    {"ht", "ht"},
    {"hy", "am"},
    {"is", "is"},
    {"jw", "id"},
    {"ka", "ge"},
    {"kk", "kz"},
    {"km", "kh"},
    {"kn", "in"},
    {"la", "va"},
    {"lb", "lu"},
    {"ln", "cd"},
    {"lo", "la"},
    {"lt", "lt"},
    {"lv", "lv"},
    {"mg", "mg"},
    {"mi", "nz"},
    {"mk", "mk"},
    {"ml", "in"},
    {"mn", "mn"},
    {"mr", "in"},
    {"mt", "mt"},
    {"my", "mm"},
    {"ne", "np"},
    {"oc", "occ"},
    {"pa", "in"},
    {"ps", "af"},
    {"sa", "in"},
    {"sd", "pk"},
    {"si", "lk"},
    {"sn", "zw"},
    {"so", "so"},
    {"sq", "al"},
    {"su", "id"},
    {"sw", "ke"},
    {"ta", "in"},
    {"te", "in"},
    {"tg", "tj"},
    {"tk", "tm"},
    {"tt", "tat"},
    {"uz", "uz"},
    {"yi", "il"},
    {"yo", "ng"},
    {"yue", "hk"},
};
constexpr std::pair<const char*, const char*> kFlags[] = {
    {"br",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#229e45"/>)SVG"
     R"SVG(<path d="M15 2.6 27 10 15 17.4 3 10Z" fill="#f8e509"/>)SVG"
     R"SVG(<circle cx="15" cy="10" r="4.6" fill="#2b49a3"/>)SVG"
     R"SVG(<path d="M10.6 9.1c3-.9 6.3-.6 8.9.9" fill="none" stroke="#fff" stroke-width="1"/>)SVG"},
    {"us",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="0" width="30" height="1.53846" fill="#b22234"/>)SVG"
     R"SVG(<rect x="0" y="3.07692" width="30" height="1.53846" fill="#b22234"/>)SVG"
     R"SVG(<rect x="0" y="6.15385" width="30" height="1.53846" fill="#b22234"/>)SVG"
     R"SVG(<rect x="0" y="9.23077" width="30" height="1.53846" fill="#b22234"/>)SVG"
     R"SVG(<rect x="0" y="12.3077" width="30" height="1.53846" fill="#b22234"/>)SVG"
     R"SVG(<rect x="0" y="15.3846" width="30" height="1.53846" fill="#b22234"/>)SVG"
     R"SVG(<rect x="0" y="18.4615" width="30" height="1.53846" fill="#b22234"/>)SVG"
     R"SVG(<rect x="0" y="0" width="13" height="10.7692" fill="#3c3b6e"/>)SVG"
     R"SVG(<circle cx="2.2" cy="2" r="0.75" fill="#fff"/>)SVG"
     R"SVG(<circle cx="6.5" cy="2" r="0.75" fill="#fff"/>)SVG"
     R"SVG(<circle cx="10.8" cy="2" r="0.75" fill="#fff"/>)SVG"
     R"SVG(<circle cx="4.3" cy="4.7" r="0.75" fill="#fff"/>)SVG"
     R"SVG(<circle cx="8.6" cy="4.7" r="0.75" fill="#fff"/>)SVG"
     R"SVG(<circle cx="2.2" cy="7.4" r="0.75" fill="#fff"/>)SVG"
     R"SVG(<circle cx="6.5" cy="7.4" r="0.75" fill="#fff"/>)SVG"
     R"SVG(<circle cx="10.8" cy="7.4" r="0.75" fill="#fff"/>)SVG"},
    {"es",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#c60b1e"/>)SVG"
     R"SVG(<rect x="0" y="5" width="30" height="10" fill="#ffc400"/>)SVG"
     R"SVG(<rect x="7" y="7.6" width="3.2" height="4.8" fill="#ad1519" rx="0.8" opacity="0.85"/>)SVG"},
    {"fr",
     R"SVG(<rect x="0" y="0" width="10.05" height="20" fill="#0055a4"/>)SVG"
     R"SVG(<rect x="10" y="0" width="10.05" height="20" fill="#fff"/>)SVG"
     R"SVG(<rect x="20" y="0" width="10.05" height="20" fill="#ef4135"/>)SVG"},
    {"it",
     R"SVG(<rect x="0" y="0" width="10.05" height="20" fill="#009246"/>)SVG"
     R"SVG(<rect x="10" y="0" width="10.05" height="20" fill="#fff"/>)SVG"
     R"SVG(<rect x="20" y="0" width="10.05" height="20" fill="#ce2b37"/>)SVG"},
    {"ro",
     R"SVG(<rect x="0" y="0" width="10.05" height="20" fill="#002b7f"/>)SVG"
     R"SVG(<rect x="10" y="0" width="10.05" height="20" fill="#fcd116"/>)SVG"
     R"SVG(<rect x="20" y="0" width="10.05" height="20" fill="#ce1126"/>)SVG"},
    {"de",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#000"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#dd0000"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#ffce00"/>)SVG"},
    {"ru",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#0039a6"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#d52b1e"/>)SVG"},
    {"nl",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#ae1c28"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#21468b"/>)SVG"},
    {"hu",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#ce2939"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#477050"/>)SVG"},
    {"bg",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#00966e"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#d62612"/>)SVG"},
    {"ir",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#239f40"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#da0000"/>)SVG"
     R"SVG(<circle cx="15" cy="10" r="2" fill="none" stroke="#da0000" stroke-width="0.9"/>)SVG"},
    {"in",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#ff9933"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#138808"/>)SVG"
     R"SVG(<circle cx="15" cy="10" r="2.4" fill="none" stroke="#000080" stroke-width="0.8"/>)SVG"
     R"SVG(<circle cx="15" cy="10" r="0.6" fill="#000080"/>)SVG"},
    {"hr",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#171796"/>)SVG"
     R"SVG(<path d="M12 5.2h6v6.3a3 3 0 0 1-6 0Z" fill="#fff" stroke="#ff0000" stroke-width="0.5"/>)SVG"
     R"SVG(<rect x="12" y="5.2" width="1.5" height="1.5" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="15" y="5.2" width="1.5" height="1.5" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="13.5" y="6.7" width="1.5" height="1.5" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="16.5" y="6.7" width="1.5" height="1.5" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="12" y="8.2" width="1.5" height="1.5" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="15" y="8.2" width="1.5" height="1.5" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="13.5" y="9.7" width="1.5" height="1.5" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="16.5" y="9.7" width="1.5" height="1.5" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="12" y="11.2" width="1.5" height="1.5" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="15" y="11.2" width="1.5" height="1.5" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="13.5" y="12.7" width="1.5" height="1.5" fill="#ff0000"/>)SVG"},
    {"rs",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#c6363c"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#0c4076"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#fff"/>)SVG"
     R"SVG(<path d="M7 5h4.4v5.4a2.2 2.2 0 0 1-4.4 0Z" fill="#c6363c" stroke="#fff" stroke-width="0.6"/>)SVG"
     R"SVG(<path d="M9.2 5.8v5.4M7.6 8.1h3.2" fill="none" stroke="#fff" stroke-width="0.7"/>)SVG"},
    {"sk",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#0b4ea2"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#ee1c25"/>)SVG"
     R"SVG(<path d="M6.6 4.6h6.2v6.6a3.1 3.1 0 0 1-6.2 0Z" fill="#ee1c25" stroke="#fff" stroke-width="0.7"/>)SVG"
     R"SVG(<path d="M9.7 5.6v7M8.1 7.6h3.2M7.6 9.6h4.2" fill="none" stroke="#fff" stroke-width="0.8"/>)SVG"
     R"SVG(<path d="M7.3 13.2a2.5 2.5 0 0 1 4.8 0a3 3 0 0 1-4.8 0Z" fill="#0b4ea2"/>)SVG"},
    {"si",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#005da4"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#ed1c24"/>)SVG"
     R"SVG(<path d="M6.5 4.4h4.4v4.8a2.2 2.2 0 0 1-4.4 0Z" fill="#005da4" stroke="#ed1c24" stroke-width="0.5"/>)SVG"
     R"SVG(<path d="M7 9.6 8.7 7.1l1.7 2.5Z" fill="#fff"/>)SVG"},
    {"pl",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="10" width="30" height="10" fill="#dc143c"/>)SVG"},
    {"ua",
     R"SVG(<rect x="0" y="0" width="30" height="10" fill="#0057b7"/>)SVG"
     R"SVG(<rect x="0" y="10" width="30" height="10" fill="#ffd700"/>)SVG"},
    {"id",
     R"SVG(<rect x="0" y="0" width="30" height="10" fill="#ce1126"/>)SVG"
     R"SVG(<rect x="0" y="10" width="30" height="10" fill="#fff"/>)SVG"},
    {"jp",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#fff"/>)SVG"
     R"SVG(<circle cx="15" cy="10" r="6" fill="#bc002d"/>)SVG"},
    {"cn",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#de2910"/>)SVG"
     R"SVG(<polygon points="5.50,2.30 6.25,4.46 8.54,4.51 6.72,5.90 7.38,8.09 5.50,6.78 3.62,8.09 4.28,5.90 2.46,4.51 4.75,4.46" fill="#ffde00"/>)SVG"
     R"SVG(<polygon points="10.50,1.15 10.75,1.86 11.50,1.88 10.90,2.33 11.12,3.05 10.50,2.62 9.88,3.05 10.10,2.33 9.50,1.88 10.25,1.86" fill="#ffde00"/>)SVG"
     R"SVG(<polygon points="12.40,3.15 12.65,3.86 13.40,3.88 12.80,4.33 13.02,5.05 12.40,4.62 11.78,5.05 12.00,4.33 11.40,3.88 12.15,3.86" fill="#ffde00"/>)SVG"
     R"SVG(<polygon points="12.40,5.95 12.65,6.66 13.40,6.68 12.80,7.13 13.02,7.85 12.40,7.42 11.78,7.85 12.00,7.13 11.40,6.68 12.15,6.66" fill="#ffde00"/>)SVG"
     R"SVG(<polygon points="10.50,7.95 10.75,8.66 11.50,8.68 10.90,9.13 11.12,9.85 10.50,9.42 9.88,9.85 10.10,9.13 9.50,8.68 10.25,8.66" fill="#ffde00"/>)SVG"},
    {"kr",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#fff"/>)SVG"
     R"SVG(<g transform="rotate(33.7 15 10)">)SVG"
     R"SVG(<path d="M10 10a5 5 0 0 1 10 0a2.5 2.5 0 0 1-5 0a2.5 2.5 0 0 0-5 0Z" fill="#cd2e3a"/>)SVG"
     R"SVG(<path d="M10 10a5 5 0 0 0 10 0a2.5 2.5 0 0 1-5 0a2.5 2.5 0 0 0-5 0Z" fill="#0047a0"/>)SVG"
     R"SVG(</g><g transform="translate(6 4.4) rotate(-56.3)" fill="#000">)SVG"
     R"SVG(<rect x="-2.2" y="-1.9" width="4.4" height="0.9"/>)SVG"
     R"SVG(<rect x="-2.2" y="-0.45" width="4.4" height="0.9"/>)SVG"
     R"SVG(<rect x="-2.2" y="1" width="4.4" height="0.9"/></g>)SVG"
     R"SVG(<g transform="translate(24 4.4) rotate(56.3)" fill="#000">)SVG"
     R"SVG(<rect x="-2.2" y="-1.9" width="4.4" height="0.9"/>)SVG"
     R"SVG(<rect x="-2.2" y="-0.45" width="4.4" height="0.9"/>)SVG"
     R"SVG(<rect x="-2.2" y="1" width="4.4" height="0.9"/></g>)SVG"
     R"SVG(<g transform="translate(6 15.6) rotate(56.3)" fill="#000">)SVG"
     R"SVG(<rect x="-2.2" y="-1.9" width="4.4" height="0.9"/>)SVG"
     R"SVG(<rect x="-2.2" y="-0.45" width="4.4" height="0.9"/>)SVG"
     R"SVG(<rect x="-2.2" y="1" width="4.4" height="0.9"/></g>)SVG"
     R"SVG(<g transform="translate(24 15.6) rotate(-56.3)" fill="#000">)SVG"
     R"SVG(<rect x="-2.2" y="-1.9" width="4.4" height="0.9"/>)SVG"
     R"SVG(<rect x="-2.2" y="-0.45" width="4.4" height="0.9"/>)SVG"
     R"SVG(<rect x="-2.2" y="1" width="4.4" height="0.9"/></g>)SVG"},
    {"tr",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#e30a17"/>)SVG"
     R"SVG(<circle cx="11.2" cy="10" r="5" fill="#fff"/>)SVG"
     R"SVG(<circle cx="12.5" cy="10" r="4" fill="#e30a17"/>)SVG"
     R"SVG(<polygon points="15.70,10.00 17.26,9.46 17.29,7.81 18.28,9.13 19.86,8.65 18.92,10.00 19.86,11.35 18.28,10.87 17.29,12.19 17.26,10.54" fill="#fff"/>)SVG"},
    {"sa",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#006c35"/>)SVG"
     R"SVG(<path d="M8 7.6c1.5-.9 2.4.6 3.6-.3s2.2.7 3.5-.2 2.3.6 3.6-.2 2 .5 3.3-.2" fill="none" stroke="#fff" stroke-width="1.1"/>)SVG"
     R"SVG(<rect x="8" y="9.4" width="13.8" height="0.9" fill="#fff"/>)SVG"
     R"SVG(<path d="M8.6 13.4h12.4l1.2-.6" fill="none" stroke="#fff" stroke-width="0.8"/>)SVG"},
    {"il",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="2" width="30" height="2.8" fill="#0038b8"/>)SVG"
     R"SVG(<rect x="0" y="15.2" width="30" height="2.8" fill="#0038b8"/>)SVG"
     R"SVG(<path d="M15 6.6 18 11.8H12ZM15 13.4 12 8.2H18Z" fill="none" stroke="#0038b8" stroke-width="0.75"/>)SVG"},
    {"bd",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#006a4e"/>)SVG"
     R"SVG(<circle cx="13.5" cy="10" r="5.6" fill="#f42a41"/>)SVG"},
    {"pk",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#01411c"/>)SVG"
     R"SVG(<rect x="0" y="0" width="7.5" height="20" fill="#fff"/>)SVG"
     R"SVG(<circle cx="19.2" cy="10.4" r="5" fill="#fff"/>)SVG"
     R"SVG(<circle cx="20.4" cy="9.4" r="4.4" fill="#01411c"/>)SVG"
     R"SVG(<polygon points="22.82,6.13 22.75,7.27 23.79,7.74 22.68,8.02 22.56,9.16 21.95,8.19 20.83,8.43 21.56,7.55 20.99,6.55 22.06,6.98" fill="#fff"/>)SVG"},
    {"my",
     R"SVG(<rect x="0" y="0" width="30" height="1.44857" fill="#cc0001"/>)SVG"
     R"SVG(<rect x="0" y="1.42857" width="30" height="1.44857" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="2.85714" width="30" height="1.44857" fill="#cc0001"/>)SVG"
     R"SVG(<rect x="0" y="4.28571" width="30" height="1.44857" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="5.71429" width="30" height="1.44857" fill="#cc0001"/>)SVG"
     R"SVG(<rect x="0" y="7.14286" width="30" height="1.44857" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="8.57143" width="30" height="1.44857" fill="#cc0001"/>)SVG"
     R"SVG(<rect x="0" y="10" width="30" height="1.44857" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="11.4286" width="30" height="1.44857" fill="#cc0001"/>)SVG"
     R"SVG(<rect x="0" y="12.8571" width="30" height="1.44857" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="14.2857" width="30" height="1.44857" fill="#cc0001"/>)SVG"
     R"SVG(<rect x="0" y="15.7143" width="30" height="1.44857" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="17.1429" width="30" height="1.44857" fill="#cc0001"/>)SVG"
     R"SVG(<rect x="0" y="18.5714" width="30" height="1.44857" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="0" width="15" height="11.4286" fill="#010066"/>)SVG"
     R"SVG(<circle cx="5.6" cy="5.7" r="3.6" fill="#fc0"/>)SVG"
     R"SVG(<circle cx="6.6" cy="5.7" r="3" fill="#010066"/>)SVG"
     R"SVG(<polygon points="10.80,3.60 11.29,5.02 12.80,5.05 11.60,5.96 12.03,7.40 10.80,6.54 9.57,7.40 10.00,5.96 8.80,5.05 10.31,5.02" fill="#fc0"/>)SVG"},
    {"vn",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#da251d"/>)SVG"
     R"SVG(<polygon points="15.00,5.00 16.27,8.65 20.14,8.73 17.05,11.07 18.17,14.77 15.00,12.56 11.83,14.77 12.95,11.07 9.86,8.73 13.73,8.65" fill="#ff0"/>)SVG"},
    {"th",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#a51931"/>)SVG"
     R"SVG(<rect x="0" y="3.33" width="30" height="13.34" fill="#f4f5f8"/>)SVG"
     R"SVG(<rect x="0" y="6.67" width="30" height="6.66" fill="#2d2a4a"/>)SVG"},
    {"se",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#006aa7"/>)SVG"
     R"SVG(<rect x="9.4" y="0" width="3.8" height="20" fill="#fecc00"/>)SVG"
     R"SVG(<rect x="0" y="8" width="30" height="4" fill="#fecc00"/>)SVG"},
    {"dk",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#c8102e"/>)SVG"
     R"SVG(<rect x="9.4" y="0" width="3.6" height="20" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="8.2" width="30" height="3.6" fill="#fff"/>)SVG"},
    {"fi",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#fff"/>)SVG"
     R"SVG(<rect x="8.3" y="0" width="5" height="20" fill="#002f6c"/>)SVG"
     R"SVG(<rect x="0" y="7.3" width="30" height="5.4" fill="#002f6c"/>)SVG"},
    {"no",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#ba0c2f"/>)SVG"
     R"SVG(<rect x="8.2" y="0" width="5.4" height="20" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="7.5" width="30" height="5" fill="#fff"/>)SVG"
     R"SVG(<rect x="9.55" y="0" width="2.7" height="20" fill="#00205b"/>)SVG"
     R"SVG(<rect x="0" y="8.75" width="30" height="2.5" fill="#00205b"/>)SVG"},
    {"cz",
     R"SVG(<rect x="0" y="0" width="30" height="10" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="10" width="30" height="10" fill="#d7141a"/>)SVG"
     R"SVG(<path d="M0 0 15 10 0 20Z" fill="#11457e"/>)SVG"},
    {"gr",
     R"SVG(<rect x="0" y="0" width="30" height="2.24222" fill="#0d5eaf"/>)SVG"
     R"SVG(<rect x="0" y="2.22222" width="30" height="2.24222" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="4.44444" width="30" height="2.24222" fill="#0d5eaf"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="2.24222" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="8.88889" width="30" height="2.24222" fill="#0d5eaf"/>)SVG"
     R"SVG(<rect x="0" y="11.1111" width="30" height="2.24222" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="2.24222" fill="#0d5eaf"/>)SVG"
     R"SVG(<rect x="0" y="15.5556" width="30" height="2.24222" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="17.7778" width="30" height="2.24222" fill="#0d5eaf"/>)SVG"
     R"SVG(<rect x="0" y="0" width="11.1" height="11.1" fill="#0d5eaf"/>)SVG"
     R"SVG(<rect x="4.44" y="0" width="2.22" height="11.1" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="4.44" width="11.1" height="2.22" fill="#fff"/>)SVG"},
    {"ct",
     R"SVG(<rect x="0" y="0" width="30" height="2.24222" fill="#fcdd09"/>)SVG"
     R"SVG(<rect x="0" y="2.22222" width="30" height="2.24222" fill="#da121a"/>)SVG"
     R"SVG(<rect x="0" y="4.44444" width="30" height="2.24222" fill="#fcdd09"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="2.24222" fill="#da121a"/>)SVG"
     R"SVG(<rect x="0" y="8.88889" width="30" height="2.24222" fill="#fcdd09"/>)SVG"
     R"SVG(<rect x="0" y="11.1111" width="30" height="2.24222" fill="#da121a"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="2.24222" fill="#fcdd09"/>)SVG"
     R"SVG(<rect x="0" y="15.5556" width="30" height="2.24222" fill="#da121a"/>)SVG"
     R"SVG(<rect x="0" y="17.7778" width="30" height="2.24222" fill="#fcdd09"/>)SVG"},
    {"za",
     R"SVG(<rect x="0" y="0" width="30" height="10" fill="#e03c31"/>)SVG"
     R"SVG(<rect x="0" y="10" width="30" height="10" fill="#001489"/>)SVG"
     R"SVG(<path d="M0 0H4.5L14.5 7H30V13H14.5L4.5 20H0Z" fill="#fff"/>)SVG"
     R"SVG(<path d="M0 1.5H3L13.5 8.2H30V11.8H13.5L3 18.5H0Z" fill="#007749"/>)SVG"
     R"SVG(<path d="M0 3.6 9.5 10 0 16.4Z" fill="#ffb81c"/>)SVG"
     R"SVG(<path d="M0 5 7.4 10 0 15Z" fill="#000"/>)SVG"},
    {"et",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#078930"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#fcdd09"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#da121a"/>)SVG"
     R"SVG(<circle cx="15" cy="10" r="5" fill="#0f47af"/>)SVG"
     R"SVG(<polygon points="15.00,6.40 15.85,8.84 18.42,8.89 16.37,10.44 17.12,12.91 15.00,11.44 12.88,12.91 13.63,10.44 11.58,8.89 14.15,8.84" fill="none" stroke="#fcdd09" stroke-width="0.6"/>)SVG"},
    {"az",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#00b5e2"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#ef3340"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#509e2f"/>)SVG"
     R"SVG(<circle cx="14.2" cy="10" r="3" fill="#fff"/>)SVG"
     R"SVG(<circle cx="15" cy="10" r="2.4" fill="#ef3340"/>)SVG"
     R"SVG(<polygon points="18.00,8.70 18.31,9.58 19.24,9.60 18.49,10.16 18.76,11.05 18.00,10.52 17.24,11.05 17.51,10.16 16.76,9.60 17.69,9.58" fill="#fff"/>)SVG"},
    {"by",
     R"SVG(<rect x="0" y="0" width="30" height="13.3" fill="#c8313e"/>)SVG"
     R"SVG(<rect x="0" y="13.3" width="30" height="6.7" fill="#4aa657"/>)SVG"
     R"SVG(<rect x="0" y="0" width="4" height="20" fill="#fff"/>)SVG"
     R"SVG(<path d="M2 0l1.2 1.6L2 3.2l-1.2-1.6Z" fill="#c8313e"/>)SVG"
     R"SVG(<path d="M2 4l1.2 1.6L2 7.2l-1.2-1.6Z" fill="#c8313e"/>)SVG"
     R"SVG(<path d="M2 8l1.2 1.6L2 11.2l-1.2-1.6Z" fill="#c8313e"/>)SVG"
     R"SVG(<path d="M2 12l1.2 1.6L2 15.2l-1.2-1.6Z" fill="#c8313e"/>)SVG"
     R"SVG(<path d="M2 16l1.2 1.6L2 19.2l-1.2-1.6Z" fill="#c8313e"/>)SVG"},
    {"bzh",
     R"SVG(<rect x="0" y="0" width="30" height="2.24222" fill="#000"/>)SVG"
     R"SVG(<rect x="0" y="2.22222" width="30" height="2.24222" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="4.44444" width="30" height="2.24222" fill="#000"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="2.24222" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="8.88889" width="30" height="2.24222" fill="#000"/>)SVG"
     R"SVG(<rect x="0" y="11.1111" width="30" height="2.24222" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="2.24222" fill="#000"/>)SVG"
     R"SVG(<rect x="0" y="15.5556" width="30" height="2.24222" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="17.7778" width="30" height="2.24222" fill="#000"/>)SVG"
     R"SVG(<rect x="0" y="0" width="13.3" height="11.1" fill="#fff"/>)SVG"
     R"SVG(<rect x="2.5" y="2" width="0.9" height="1.8" fill="#000"/>)SVG"
     R"SVG(<rect x="6.2" y="2" width="0.9" height="1.8" fill="#000"/>)SVG"
     R"SVG(<rect x="9.9" y="2" width="0.9" height="1.8" fill="#000"/>)SVG"
     R"SVG(<rect x="4.3" y="6" width="0.9" height="1.8" fill="#000"/>)SVG"
     R"SVG(<rect x="8" y="6" width="0.9" height="1.8" fill="#000"/>)SVG"
     R"SVG(<rect x="2.5" y="8.5" width="0.9" height="1.8" fill="#000"/>)SVG"
     R"SVG(<rect x="9.9" y="8.5" width="0.9" height="1.8" fill="#000"/>)SVG"},
    {"ba",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#002395"/>)SVG"
     R"SVG(<path d="M8 0H24V16Z" fill="#fecb00"/>)SVG"
     R"SVG(<polygon points="6.20,-0.50 6.41,0.11 7.06,0.12 6.54,0.51 6.73,1.13 6.20,0.76 5.67,1.13 5.86,0.51 5.34,0.12 5.99,0.11" fill="#fff"/>)SVG"
     R"SVG(<polygon points="8.26,1.56 8.47,2.17 9.12,2.18 8.60,2.57 8.79,3.19 8.26,2.82 7.73,3.19 7.92,2.57 7.40,2.18 8.05,2.17" fill="#fff"/>)SVG"
     R"SVG(<polygon points="10.32,3.62 10.53,4.23 11.18,4.24 10.66,4.63 10.85,5.25 10.32,4.88 9.79,5.25 9.98,4.63 9.46,4.24 10.11,4.23" fill="#fff"/>)SVG"
     R"SVG(<polygon points="12.38,5.68 12.59,6.29 13.24,6.30 12.72,6.69 12.91,7.31 12.38,6.94 11.85,7.31 12.04,6.69 11.52,6.30 12.17,6.29" fill="#fff"/>)SVG"
     R"SVG(<polygon points="14.44,7.74 14.65,8.35 15.30,8.36 14.78,8.75 14.97,9.37 14.44,9.00 13.91,9.37 14.10,8.75 13.58,8.36 14.23,8.35" fill="#fff"/>)SVG"
     R"SVG(<polygon points="16.50,9.80 16.71,10.41 17.36,10.42 16.84,10.81 17.03,11.43 16.50,11.06 15.97,11.43 16.16,10.81 15.64,10.42 16.29,10.41" fill="#fff"/>)SVG"
     R"SVG(<polygon points="18.56,11.86 18.77,12.47 19.42,12.48 18.90,12.87 19.09,13.49 18.56,13.12 18.03,13.49 18.22,12.87 17.70,12.48 18.35,12.47" fill="#fff"/>)SVG"
     R"SVG(<polygon points="20.62,13.92 20.83,14.53 21.48,14.54 20.96,14.93 21.15,15.55 20.62,15.18 20.09,15.55 20.28,14.93 19.76,14.54 20.41,14.53" fill="#fff"/>)SVG"
     R"SVG(<polygon points="22.68,15.98 22.89,16.59 23.54,16.60 23.02,16.99 23.21,17.61 22.68,17.24 22.15,17.61 22.34,16.99 21.82,16.60 22.47,16.59" fill="#fff"/>)SVG"},
    {"wls",
     R"SVG(<rect x="0" y="0" width="30" height="10" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="10" width="30" height="10" fill="#00b140"/>)SVG"
     R"SVG(<path d="M9 13c1-3 4-5 7-5 2 0 3-1.5 5-1.2-1 1 0 2-1.5 2.8 1 .5 1 2 0 2.5l1.5 2.5h-2l-1-1.5c-1 .3-2 .3-3 .2l.5 2.3h-2l-.8-2.6c-1.3.2-2.5.6-3.3 1.8L9 14.6c-1 .4-2 0-2.5-.8z" fill="#d30731"/>)SVG"},
    {"ee",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#0072ce"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#000"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#fff"/>)SVG"},
    {"eus",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#d52b1e"/>)SVG"
     R"SVG(<path d="M0 0 30 20M30 0 0 20" fill="none" stroke="#009b48" stroke-width="3"/>)SVG"
     R"SVG(<rect x="13.5" y="0" width="3" height="20" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="8.5" width="30" height="3" fill="#fff"/>)SVG"},
    {"fo",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#fff"/>)SVG"
     R"SVG(<rect x="8" y="0" width="5" height="20" fill="#0065bd"/>)SVG"
     R"SVG(<rect x="0" y="7.5" width="30" height="5" fill="#0065bd"/>)SVG"
     R"SVG(<rect x="9" y="0" width="3" height="20" fill="#ef303e"/>)SVG"
     R"SVG(<rect x="0" y="8.5" width="30" height="3" fill="#ef303e"/>)SVG"},
    {"gal",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#fff"/>)SVG"
     R"SVG(<path d="M0 0H3.5L30 17.5V20H26.5L0 2.5Z" fill="#0099cc"/>)SVG"},
    {"ng",
     R"SVG(<rect x="0" y="0" width="10.05" height="20" fill="#008751"/>)SVG"
     R"SVG(<rect x="10" y="0" width="10.05" height="20" fill="#fff"/>)SVG"
     R"SVG(<rect x="20" y="0" width="10.05" height="20" fill="#008751"/>)SVG"},
    {"hawaii",
     R"SVG(<rect x="0" y="0" width="30" height="2.55" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="2.5" width="30" height="2.55" fill="#c8102e"/>)SVG"
     R"SVG(<rect x="0" y="5" width="30" height="2.55" fill="#012169"/>)SVG"
     R"SVG(<rect x="0" y="7.5" width="30" height="2.55" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="10" width="30" height="2.55" fill="#c8102e"/>)SVG"
     R"SVG(<rect x="0" y="12.5" width="30" height="2.55" fill="#012169"/>)SVG"
     R"SVG(<rect x="0" y="15" width="30" height="2.55" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="17.5" width="30" height="2.55" fill="#c8102e"/>)SVG"
     R"SVG(<rect x="0" y="0" width="13" height="10" fill="#012169"/>)SVG"
     R"SVG(<path d="M0 0 13 10M13 0 0 10" fill="none" stroke="#fff" stroke-width="2"/>)SVG"
     R"SVG(<path d="M0 0 13 10M13 0 0 10" fill="none" stroke="#c8102e" stroke-width="0.7"/>)SVG"
     R"SVG(<rect x="5.2" y="0" width="2.6" height="10" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="3.7" width="13" height="2.6" fill="#fff"/>)SVG"
     R"SVG(<rect x="5.8" y="0" width="1.4" height="10" fill="#c8102e"/>)SVG"
     R"SVG(<rect x="0" y="4.3" width="13" height="1.4" fill="#c8102e"/>)SVG"},
    {"ht",
     R"SVG(<rect x="0" y="0" width="30" height="10" fill="#00209f"/>)SVG"
     R"SVG(<rect x="0" y="10" width="30" height="10" fill="#d21034"/>)SVG"
     R"SVG(<rect x="11" y="6.5" width="8" height="7" fill="#fff"/>)SVG"
     R"SVG(<rect x="13.5" y="8.5" width="3" height="3" fill="#016a16"/>)SVG"},
    {"am",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#d90012"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#0033a0"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#f2a800"/>)SVG"},
    {"is",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#02529c"/>)SVG"
     R"SVG(<rect x="8" y="0" width="5.4" height="20" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="7.3" width="30" height="5.4" fill="#fff"/>)SVG"
     R"SVG(<rect x="9" y="0" width="3.4" height="20" fill="#dc1e35"/>)SVG"
     R"SVG(<rect x="0" y="8.3" width="30" height="3.4" fill="#dc1e35"/>)SVG"},
    {"ge",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#fff"/>)SVG"
     R"SVG(<rect x="13" y="0" width="4" height="20" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="0" y="8" width="30" height="4" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="5.9" y="2" width="1.2" height="4" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="4.5" y="3.4" width="4" height="1.2" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="22.9" y="2" width="1.2" height="4" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="21.5" y="3.4" width="4" height="1.2" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="5.9" y="14" width="1.2" height="4" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="4.5" y="15.4" width="4" height="1.2" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="22.9" y="14" width="1.2" height="4" fill="#ff0000"/>)SVG"
     R"SVG(<rect x="21.5" y="15.4" width="4" height="1.2" fill="#ff0000"/>)SVG"},
    {"kz",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#00afca"/>)SVG"
     R"SVG(<circle cx="15" cy="8.5" r="3.2" fill="#fec50c"/>)SVG"
     R"SVG(<rect x="1.5" y="0" width="1.5" height="20" fill="#fec50c"/>)SVG"
     R"SVG(<path d="M9.5 13c2 1.2 4 1.6 5.5 1.6s3.5-.4 5.5-1.6c-1.6 2-3.5 2.8-5.5 2.8s-3.9-.8-5.5-2.8z" fill="#fec50c"/>)SVG"},
    {"kh",
     R"SVG(<rect x="0" y="0" width="30" height="5" fill="#032ea1"/>)SVG"
     R"SVG(<rect x="0" y="5" width="30" height="10" fill="#e00025"/>)SVG"
     R"SVG(<rect x="0" y="15" width="30" height="5" fill="#032ea1"/>)SVG"
     R"SVG(<path d="M10 13.5h10v-1.2h-1v-2h-.8v-1.8h-.6V7h-.6V5.6h-.4L15 4.3l-.6 1.3H14V7h-.6v1.5h-.6v1.8H12v2h-1v1.2Z" fill="#fff"/>)SVG"},
    {"va",
     R"SVG(<rect x="0" y="0" width="15" height="20" fill="#ffe000"/>)SVG"
     R"SVG(<rect x="15" y="0" width="15" height="20" fill="#fff"/>)SVG"
     R"SVG(<path d="M19 7l4 6M23 7l-4 6" fill="none" stroke="#c7a000" stroke-width="0.9"/>)SVG"
     R"SVG(<circle cx="21" cy="6" r="1.1" fill="none" stroke="#c7a000" stroke-width="0.6"/>)SVG"},
    {"lu",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#ed2939"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#00a1de"/>)SVG"},
    {"cd",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#007fff"/>)SVG"
     R"SVG(<path d="M0 20 30 0" fill="none" stroke="#f7d618" stroke-width="6.5"/>)SVG"
     R"SVG(<path d="M0 20 30 0" fill="none" stroke="#ce1021" stroke-width="4.5"/>)SVG"
     R"SVG(<polygon points="5.00,1.50 5.71,3.53 7.85,3.57 6.14,4.87 6.76,6.93 5.00,5.70 3.24,6.93 3.86,4.87 2.15,3.57 4.29,3.53" fill="#f7d618"/>)SVG"},
    {"la",
     R"SVG(<rect x="0" y="0" width="30" height="5" fill="#ce1126"/>)SVG"
     R"SVG(<rect x="0" y="5" width="30" height="10" fill="#002868"/>)SVG"
     R"SVG(<rect x="0" y="15" width="30" height="5" fill="#ce1126"/>)SVG"
     R"SVG(<circle cx="15" cy="10" r="4" fill="#fff"/>)SVG"},
    {"lt",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#fdb913"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#006a44"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#c1272d"/>)SVG"},
    {"lv",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#9e3039"/>)SVG"
     R"SVG(<rect x="0" y="8" width="30" height="4" fill="#fff"/>)SVG"},
    {"mg",
     R"SVG(<rect x="0" y="0" width="10" height="20" fill="#fff"/>)SVG"
     R"SVG(<rect x="10" y="0" width="20" height="10" fill="#fc3d32"/>)SVG"
     R"SVG(<rect x="10" y="10" width="20" height="10" fill="#007e3a"/>)SVG"},
    {"nz",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#00247d"/>)SVG"
     R"SVG(<rect x="0" y="0" width="13" height="10" fill="#012169"/>)SVG"
     R"SVG(<path d="M0 0 13 10M13 0 0 10" fill="none" stroke="#fff" stroke-width="2"/>)SVG"
     R"SVG(<path d="M0 0 13 10M13 0 0 10" fill="none" stroke="#c8102e" stroke-width="0.7"/>)SVG"
     R"SVG(<rect x="5.2" y="0" width="2.6" height="10" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="3.7" width="13" height="2.6" fill="#fff"/>)SVG"
     R"SVG(<rect x="5.8" y="0" width="1.4" height="10" fill="#c8102e"/>)SVG"
     R"SVG(<rect x="0" y="4.3" width="13" height="1.4" fill="#c8102e"/>)SVG"
     R"SVG(<polygon points="22.00,13.00 22.35,14.01 23.43,14.04 22.57,14.69 22.88,15.71 22.00,15.10 21.12,15.71 21.43,14.69 20.57,14.04 21.65,14.01" fill="#fff"/>)SVG"
     R"SVG(<polygon points="22.00,13.50 22.24,14.18 22.95,14.19 22.38,14.62 22.59,15.31 22.00,14.90 21.41,15.31 21.62,14.62 21.05,14.19 21.76,14.18" fill="#cc142b"/>)SVG"
     R"SVG(<polygon points="25.50,6.50 25.85,7.51 26.93,7.54 26.07,8.19 26.38,9.21 25.50,8.60 24.62,9.21 24.93,8.19 24.07,7.54 25.15,7.51" fill="#fff"/>)SVG"
     R"SVG(<polygon points="25.50,7.00 25.74,7.68 26.45,7.69 25.88,8.12 26.09,8.81 25.50,8.40 24.91,8.81 25.12,8.12 24.55,7.69 25.26,7.68" fill="#cc142b"/>)SVG"
     R"SVG(<polygon points="19.50,5.50 19.85,6.51 20.93,6.54 20.07,7.19 20.38,8.21 19.50,7.60 18.62,8.21 18.93,7.19 18.07,6.54 19.15,6.51" fill="#fff"/>)SVG"
     R"SVG(<polygon points="19.50,6.00 19.74,6.68 20.45,6.69 19.88,7.12 20.09,7.81 19.50,7.40 18.91,7.81 19.12,7.12 18.55,6.69 19.26,6.68" fill="#cc142b"/>)SVG"
     R"SVG(<polygon points="22.50,2.00 22.85,3.01 23.93,3.04 23.07,3.69 23.38,4.71 22.50,4.10 21.62,4.71 21.93,3.69 21.07,3.04 22.15,3.01" fill="#fff"/>)SVG"
     R"SVG(<polygon points="22.50,2.50 22.74,3.18 23.45,3.19 22.88,3.62 23.09,4.31 22.50,3.90 21.91,4.31 22.12,3.62 21.55,3.19 22.26,3.18" fill="#cc142b"/>)SVG"},
    {"mk",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#d20000"/>)SVG"
     R"SVG(<polygon points="15,10 0,0 4.5,0" fill="#ffe600"/>)SVG"
     R"SVG(<polygon points="15,10 30,0 25.5,0" fill="#ffe600"/>)SVG"
     R"SVG(<polygon points="15,10 0,20 4.5,20" fill="#ffe600"/>)SVG"
     R"SVG(<polygon points="15,10 30,20 25.5,20" fill="#ffe600"/>)SVG"
     R"SVG(<polygon points="15,10 0,7.8 0,12.2" fill="#ffe600"/>)SVG"
     R"SVG(<polygon points="15,10 30,7.8 30,12.2" fill="#ffe600"/>)SVG"
     R"SVG(<polygon points="15,10 13.2,0 16.8,0" fill="#ffe600"/>)SVG"
     R"SVG(<polygon points="15,10 13.2,20 16.8,20" fill="#ffe600"/>)SVG"
     R"SVG(<circle cx="15" cy="10" r="3.8" fill="#d20000"/>)SVG"
     R"SVG(<circle cx="15" cy="10" r="3" fill="#ffe600"/>)SVG"},
    {"mn",
     R"SVG(<rect x="0" y="0" width="10.05" height="20" fill="#c4272f"/>)SVG"
     R"SVG(<rect x="10" y="0" width="10.05" height="20" fill="#015197"/>)SVG"
     R"SVG(<rect x="20" y="0" width="10.05" height="20" fill="#c4272f"/>)SVG"
     R"SVG(<circle cx="5" cy="6" r="1.2" fill="#f9cf02"/>)SVG"
     R"SVG(<rect x="3.6" y="8" width="2.8" height="0.8" fill="#f9cf02"/>)SVG"
     R"SVG(<rect x="3.6" y="13" width="2.8" height="0.8" fill="#f9cf02"/>)SVG"
     R"SVG(<rect x="2.6" y="8" width="0.8" height="6" fill="#f9cf02"/>)SVG"
     R"SVG(<rect x="6.6" y="8" width="0.8" height="6" fill="#f9cf02"/>)SVG"
     R"SVG(<circle cx="5" cy="10.9" r="1.1" fill="#f9cf02"/>)SVG"},
    {"mt",
     R"SVG(<rect x="0" y="0" width="15" height="20" fill="#fff"/>)SVG"
     R"SVG(<rect x="15" y="0" width="15" height="20" fill="#cf142b"/>)SVG"
     R"SVG(<rect x="2.5" y="2.6" width="4" height="1.2" fill="#9d9d9d"/>)SVG"
     R"SVG(<rect x="3.9" y="1.2" width="1.2" height="4" fill="#9d9d9d"/>)SVG"},
    {"mm",
     R"SVG(<rect x="0" y="0" width="30" height="6.71667" fill="#fecb00"/>)SVG"
     R"SVG(<rect x="0" y="6.66667" width="30" height="6.71667" fill="#34b233"/>)SVG"
     R"SVG(<rect x="0" y="13.3333" width="30" height="6.71667" fill="#ea2839"/>)SVG"
     R"SVG(<polygon points="15.00,4.60 16.41,8.66 20.71,8.75 17.28,11.34 18.53,15.45 15.00,13.00 11.47,15.45 12.72,11.34 9.29,8.75 13.59,8.66" fill="#fff"/>)SVG"},
    {"np",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#eef0f3"/>)SVG"
     R"SVG(<path d="M6 1 22 9.5H11.5L22 19H6Z" fill="#003893"/>)SVG"
     R"SVG(<path d="M7 2.6 19 8.6H9.3L19 17.8H7Z" fill="#dc143c"/>)SVG"
     R"SVG(<circle cx="10" cy="6.6" r="1.2" fill="#fff"/>)SVG"
     R"SVG(<circle cx="10" cy="13.6" r="1.4" fill="#fff"/>)SVG"},
    {"occ",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#d52b1e"/>)SVG"
     R"SVG(<rect x="13.7" y="3" width="2.6" height="14" fill="#ffd700"/>)SVG"
     R"SVG(<rect x="8" y="8.7" width="14" height="2.6" fill="#ffd700"/>)SVG"
     R"SVG(<circle cx="15" cy="2.6" r="1.1" fill="#ffd700"/>)SVG"
     R"SVG(<circle cx="15" cy="17.4" r="1.1" fill="#ffd700"/>)SVG"
     R"SVG(<circle cx="7.6" cy="10" r="1.1" fill="#ffd700"/>)SVG"
     R"SVG(<circle cx="22.4" cy="10" r="1.1" fill="#ffd700"/>)SVG"},
    {"af",
     R"SVG(<rect x="0" y="0" width="10.05" height="20" fill="#000"/>)SVG"
     R"SVG(<rect x="10" y="0" width="10.05" height="20" fill="#be0000"/>)SVG"
     R"SVG(<rect x="20" y="0" width="10.05" height="20" fill="#007a36"/>)SVG"
     R"SVG(<circle cx="15" cy="10" r="3" fill="none" stroke="#fff" stroke-width="0.8"/>)SVG"
     R"SVG(<rect x="13.8" y="8.6" width="2.4" height="2.4" fill="#fff"/>)SVG"},
    {"lk",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#ffbe29"/>)SVG"
     R"SVG(<rect x="1" y="1" width="4" height="18" fill="#00534e"/>)SVG"
     R"SVG(<rect x="5" y="1" width="4" height="18" fill="#eb7400"/>)SVG"
     R"SVG(<rect x="10" y="1" width="19" height="18" fill="#8d153a"/>)SVG"
     R"SVG(<path d="M14 14.5c.5-2.5 2-4 3.5-4.5l.5-2.5c1.2-.6 2.6-.2 3.4.8l1.6-.2-.4 1.6c.5 1.3.2 2.6-.8 3.3l1.7 1.5h-2.2l-.8-1c-1.5.6-3 .6-4.4.2l.2 1.8Z" fill="#ffbe29"/>)SVG"},
    {"zw",
     R"SVG(<rect x="0" y="0" width="30" height="2.90714" fill="#006400"/>)SVG"
     R"SVG(<rect x="0" y="2.85714" width="30" height="2.90714" fill="#ffd200"/>)SVG"
     R"SVG(<rect x="0" y="5.71429" width="30" height="2.90714" fill="#d40000"/>)SVG"
     R"SVG(<rect x="0" y="8.57143" width="30" height="2.90714" fill="#000"/>)SVG"
     R"SVG(<rect x="0" y="11.4286" width="30" height="2.90714" fill="#d40000"/>)SVG"
     R"SVG(<rect x="0" y="14.2857" width="30" height="2.90714" fill="#ffd200"/>)SVG"
     R"SVG(<rect x="0" y="17.1429" width="30" height="2.90714" fill="#006400"/>)SVG"
     R"SVG(<path d="M0 0 11 10 0 20Z" fill="#fff" stroke="#000" stroke-width="0.6"/>)SVG"
     R"SVG(<polygon points="3.80,7.80 4.32,9.29 5.89,9.32 4.64,10.27 5.09,11.78 3.80,10.88 2.51,11.78 2.96,10.27 1.71,9.32 3.28,9.29" fill="#d40000"/>)SVG"},
    {"so",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#4189dd"/>)SVG"
     R"SVG(<polygon points="15.00,5.20 16.22,8.72 19.95,8.79 16.98,11.04 18.06,14.61 15.00,12.48 11.94,14.61 13.02,11.04 10.05,8.79 13.78,8.72" fill="#fff"/>)SVG"},
    {"al",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#e41e20"/>)SVG"
     R"SVG(<path d="M15 4c-1 1-1.5 2-1.4 3-1.5-1.5-3.5-2-5.6-1.6 1.6.8 2.9 2 3.6 3.6-1.4-.4-2.8-.2-4 .6 1.6.3 3 1 4 2.2l-1 2.2 2.4-.6.9 2.6.9-2.6 2.4.6-1-2.2c1-1.2 2.4-1.9 4-2.2-1.2-.8-2.6-1-4-.6.7-1.6 2-2.8 3.6-3.6-2.1-.4-4.1.1-5.6 1.6.1-1-.4-2-1.4-3z" fill="#000"/>)SVG"},
    {"ke",
     R"SVG(<rect x="0" y="0" width="30" height="6" fill="#000"/>)SVG"
     R"SVG(<rect x="0" y="6" width="30" height="1.4" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="7.4" width="30" height="5.2" fill="#bb0000"/>)SVG"
     R"SVG(<rect x="0" y="12.6" width="30" height="1.4" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="14" width="30" height="6" fill="#006600"/>)SVG"
     R"SVG(<path d="M15 3.5c2.2 2 2.8 4.4 2.8 6.5s-.6 4.5-2.8 6.5c-2.2-2-2.8-4.4-2.8-6.5s.6-4.5 2.8-6.5z" fill="#bb0000" stroke="#000" stroke-width="0.5"/>)SVG"
     R"SVG(<rect x="14.6" y="5" width="0.8" height="10" fill="#fff"/>)SVG"},
    {"tj",
     R"SVG(<rect x="0" y="0" width="30" height="6" fill="#cc0000"/>)SVG"
     R"SVG(<rect x="0" y="6" width="30" height="8" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="14" width="30" height="6" fill="#006600"/>)SVG"
     R"SVG(<path d="M13 11.4h4l.4-1.4-1.2.6L15 9l-1.2 1.6-1.2-.6Z" fill="#f8c300"/>)SVG"
     R"SVG(<polygon points="17.77,8.50 17.89,8.84 18.25,8.85 17.96,9.06 18.07,9.40 17.77,9.20 17.48,9.40 17.58,9.06 17.30,8.85 17.65,8.84" fill="#f8c300"/>)SVG"
     R"SVG(<polygon points="16.60,7.33 16.72,7.67 17.08,7.67 16.79,7.89 16.89,8.23 16.60,8.03 16.31,8.23 16.41,7.89 16.12,7.67 16.48,7.67" fill="#f8c300"/>)SVG"
     R"SVG(<polygon points="15.00,6.90 15.12,7.24 15.48,7.25 15.19,7.46 15.29,7.80 15.00,7.60 14.71,7.80 14.81,7.46 14.52,7.25 14.88,7.24" fill="#f8c300"/>)SVG"
     R"SVG(<polygon points="13.40,7.33 13.52,7.67 13.88,7.67 13.59,7.89 13.69,8.23 13.40,8.03 13.11,8.23 13.21,7.89 12.92,7.67 13.28,7.67" fill="#f8c300"/>)SVG"
     R"SVG(<polygon points="12.23,8.50 12.35,8.84 12.70,8.85 12.42,9.06 12.52,9.40 12.23,9.20 11.93,9.40 12.04,9.06 11.75,8.85 12.11,8.84" fill="#f8c300"/>)SVG"},
    {"tm",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#00843d"/>)SVG"
     R"SVG(<rect x="4" y="0" width="5" height="20" fill="#d22630"/>)SVG"
     R"SVG(<circle cx="6.5" cy="2.5" r="1.3" fill="#ffb81c"/>)SVG"
     R"SVG(<circle cx="6.5" cy="7.5" r="1.3" fill="#ffb81c"/>)SVG"
     R"SVG(<circle cx="6.5" cy="12.5" r="1.3" fill="#ffb81c"/>)SVG"
     R"SVG(<circle cx="6.5" cy="17.5" r="1.3" fill="#ffb81c"/>)SVG"
     R"SVG(<circle cx="13.5" cy="5" r="2.6" fill="#fff"/>)SVG"
     R"SVG(<circle cx="14.6" cy="4.6" r="2.4" fill="#00843d"/>)SVG"
     R"SVG(<polygon points="16.60,2.45 16.73,2.82 17.12,2.83 16.81,3.07 16.92,3.44 16.60,3.22 16.28,3.44 16.39,3.07 16.08,2.83 16.47,2.82" fill="#fff"/>)SVG"
     R"SVG(<polygon points="17.80,4.05 17.93,4.42 18.32,4.43 18.01,4.67 18.12,5.04 17.80,4.82 17.48,5.04 17.59,4.67 17.28,4.43 17.67,4.42" fill="#fff"/>)SVG"
     R"SVG(<polygon points="16.60,5.65 16.73,6.02 17.12,6.03 16.81,6.27 16.92,6.64 16.60,6.42 16.28,6.64 16.39,6.27 16.08,6.03 16.47,6.02" fill="#fff"/>)SVG"},
    {"tat",
     R"SVG(<rect x="0" y="0" width="30" height="9.4" fill="#00a651"/>)SVG"
     R"SVG(<rect x="0" y="9.4" width="30" height="1.2" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="10.6" width="30" height="9.4" fill="#ed1c24"/>)SVG"},
    {"uz",
     R"SVG(<rect x="0" y="0" width="30" height="6.4" fill="#0099b5"/>)SVG"
     R"SVG(<rect x="0" y="6.4" width="30" height="0.6" fill="#ce1126"/>)SVG"
     R"SVG(<rect x="0" y="7" width="30" height="6" fill="#fff"/>)SVG"
     R"SVG(<rect x="0" y="13" width="30" height="0.6" fill="#ce1126"/>)SVG"
     R"SVG(<rect x="0" y="13.6" width="30" height="6.4" fill="#1eb53a"/>)SVG"
     R"SVG(<circle cx="4.5" cy="3.2" r="2.2" fill="#fff"/>)SVG"
     R"SVG(<circle cx="5.4" cy="3.2" r="2" fill="#0099b5"/>)SVG"
     R"SVG(<polygon points="8.50,1.00 8.62,1.34 8.98,1.35 8.69,1.56 8.79,1.90 8.50,1.70 8.21,1.90 8.31,1.56 8.02,1.35 8.38,1.34" fill="#fff"/>)SVG"
     R"SVG(<polygon points="10.00,1.00 10.12,1.34 10.48,1.35 10.19,1.56 10.29,1.90 10.00,1.70 9.71,1.90 9.81,1.56 9.52,1.35 9.88,1.34" fill="#fff"/>)SVG"
     R"SVG(<polygon points="11.50,1.00 11.62,1.34 11.98,1.35 11.69,1.56 11.79,1.90 11.50,1.70 11.21,1.90 11.31,1.56 11.02,1.35 11.38,1.34" fill="#fff"/>)SVG"
     R"SVG(<polygon points="10.00,2.50 10.12,2.84 10.48,2.85 10.19,3.06 10.29,3.40 10.00,3.20 9.71,3.40 9.81,3.06 9.52,2.85 9.88,2.84" fill="#fff"/>)SVG"
     R"SVG(<polygon points="11.50,2.50 11.62,2.84 11.98,2.85 11.69,3.06 11.79,3.40 11.50,3.20 11.21,3.40 11.31,3.06 11.02,2.85 11.38,2.84" fill="#fff"/>)SVG"
     R"SVG(<polygon points="11.50,4.10 11.62,4.44 11.98,4.45 11.69,4.66 11.79,5.00 11.50,4.80 11.21,5.00 11.31,4.66 11.02,4.45 11.38,4.44" fill="#fff"/>)SVG"},
    {"hk",
     R"SVG(<rect x="0" y="0" width="30" height="20" fill="#de2910"/>)SVG"
     R"SVG(<ellipse cx="15" cy="6.8" rx="1.7" ry="3.1" fill="#fff" transform="rotate(0 15 10)"/>)SVG"
     R"SVG(<ellipse cx="15" cy="6.8" rx="1.7" ry="3.1" fill="#fff" transform="rotate(72 15 10)"/>)SVG"
     R"SVG(<ellipse cx="15" cy="6.8" rx="1.7" ry="3.1" fill="#fff" transform="rotate(144 15 10)"/>)SVG"
     R"SVG(<ellipse cx="15" cy="6.8" rx="1.7" ry="3.1" fill="#fff" transform="rotate(216 15 10)"/>)SVG"
     R"SVG(<ellipse cx="15" cy="6.8" rx="1.7" ry="3.1" fill="#fff" transform="rotate(288 15 10)"/>)SVG"},
    {"ph",
     R"SVG(<rect x="0" y="0" width="30" height="10" fill="#0038a8"/>)SVG"
     R"SVG(<rect x="0" y="10" width="30" height="10" fill="#ce1126"/>)SVG"
     R"SVG(<path d="M0 0 17.3 10 0 20Z" fill="#fff"/>)SVG"
     R"SVG(<circle cx="5.8" cy="10" r="2.1" fill="#fcd116"/>)SVG"
     R"SVG(<polygon points="1.60,1.60 1.84,2.28 2.55,2.29 1.98,2.72 2.19,3.41 1.60,3.00 1.01,3.41 1.22,2.72 0.65,2.29 1.36,2.28" fill="#fcd116"/>)SVG"
     R"SVG(<polygon points="1.60,16.40 1.84,17.08 2.55,17.09 1.98,17.52 2.19,18.21 1.60,17.80 1.01,18.21 1.22,17.52 0.65,17.09 1.36,17.08" fill="#fcd116"/>)SVG"
     R"SVG(<polygon points="14.00,9.00 14.24,9.68 14.95,9.69 14.38,10.12 14.59,10.81 14.00,10.40 13.41,10.81 13.62,10.12 13.05,9.69 13.76,9.68" fill="#fcd116"/>)SVG"},
};

// The flag's SVG body for a language, or nullptr.
const char* FlagBody(std::string_view code) {
    for (const auto& [language, country] : kFlagCountry) {
        if (code == language) {
            for (const auto& [name, body] : kFlags) {
                if (std::string_view(country) == name) {
                    return body;
                }
            }
        }
    }
    return nullptr;
}

// FlowVoice's provider marks (24×24), each on its brand's tile.
const char* ProviderLogoBody(std::string_view id) {
    if (id == "groq") {
        return "<rect width=\"24\" height=\"24\" rx=\"6\" fill=\"#F55036\"/>"
               "<circle cx=\"12\" cy=\"10.6\" r=\"4.3\" fill=\"none\" stroke=\"#fff\" "
               "stroke-width=\"2.3\"/><path d=\"M16.3 10.4v4.4a4.1 4.1 0 0 1-7.4 2.4\" "
               "fill=\"none\" stroke=\"#fff\" stroke-width=\"2.3\" stroke-linecap=\"round\"/>";
    }
    if (id == "gemini") {
        return "<rect width=\"24\" height=\"24\" rx=\"6\" fill=\"#1A73E8\"/>"
               "<g transform=\"translate(5 5) scale(0.5833)\"><path fill=\"#fff\" d=\"M11.04 "
               "19.32Q12 21.51 12 24q0-2.49.93-4.68.96-2.19 2.58-3.81t3.81-2.55Q21.51 12 24 "
               "12q-2.49 0-4.68-.93a12.3 12.3 0 0 1-3.81-2.58 12.3 12.3 0 0 1-2.58-3.81Q12 2.49 "
               "12 0q0 2.49-.96 4.68-.93 2.19-2.55 3.81a12.3 12.3 0 0 1-3.81 2.58Q2.49 12 0 12q2.49 "
               "0 4.68.96 2.19.93 3.81 2.55t2.55 3.81\"/></g>";
    }
    if (id == "openai") {
        return "<rect width=\"24\" height=\"24\" rx=\"6\" fill=\"#ECECEC\"/>"
               "<g transform=\"translate(5 5) scale(0.5833)\"><path fill=\"#0B0B0C\" d=\"M22.2819 "
               "9.8211a5.9847 5.9847 0 0 0-.5157-4.9108 6.0462 6.0462 0 0 0-6.5098-2.9A6.0651 "
               "6.0651 0 0 0 4.9807 4.1818a5.9847 5.9847 0 0 0-3.9977 2.9 6.0462 6.0462 0 0 0 "
               ".7427 7.0966 5.98 5.98 0 0 0 .511 4.9107 6.051 6.051 0 0 0 6.5146 2.9001A5.9847 "
               "5.9847 0 0 0 13.2599 24a6.0557 6.0557 0 0 0 5.7718-4.2058 5.9894 5.9894 0 0 0 "
               "3.9977-2.9001 6.0557 6.0557 0 0 0-.7475-7.0729zm-9.022 12.6081a4.4755 4.4755 0 0 "
               "1-2.8764-1.0408l.1419-.0804 4.7783-2.7582a.7948.7948 0 0 0 "
               ".3927-.6813v-6.7369l2.02 1.1686a.071.071 0 0 1 .038.052v5.5826a4.504 4.504 0 0 "
               "1-4.4945 4.4944zm-9.6607-4.1254a4.4708 4.4708 0 0 1-.5346-3.0137l.142.0852 4.783 "
               "2.7582a.7712.7712 0 0 0 .7806 0l5.8428-3.3685v2.3324a.0804.0804 0 0 1-.0332.0615L9.74 "
               "19.9502a4.4992 4.4992 0 0 1-6.1408-1.6464zM2.3408 7.8956a4.485 4.485 0 0 1 "
               "2.3655-1.9728V11.6a.7664.7664 0 0 0 .3879.6765l5.8144 3.3543-2.0201 "
               "1.1685a.0757.0757 0 0 1-.071 0l-4.8303-2.7865A4.504 4.504 0 0 1 2.3408 "
               "7.872zm16.5963 3.8558L13.1038 8.364 15.1192 7.2a.0757.0757 0 0 1 .071 0l4.8303 "
               "2.7913a4.4944 4.4944 0 0 1-.6765 8.1042v-5.6772a.79.79 0 0 0-.407-.667zm2.0107-3.0231l-.142-.0852-4.7735-2.7818a.7759.7759 "
               "0 0 0-.7854 0L9.409 9.2297V6.8974a.0662.0662 0 0 1 .0284-.0615l4.8303-2.7866a4.4992 "
               "4.4992 0 0 1 6.6802 4.66zM8.3065 12.863l-2.02-1.1638a.0804.0804 0 0 "
               "1-.038-.0567V6.0742a4.4992 4.4992 0 0 1 7.3757-3.4537l-.142.0805L8.704 "
               "5.459a.7948.7948 0 0 0-.3927.6813zm1.0976-2.3654l2.602-1.4998 2.6069 "
               "1.4998v2.9994l-2.5974 1.4997-2.6067-1.4997Z\"/></g>";
    }
    if (id == "openrouter") {
        return "<rect width=\"24\" height=\"24\" rx=\"6\" fill=\"#6467F2\"/>"
               "<path d=\"M4.5 12h4.2c2.2 0 2.8-4.5 6.2-4.5h3.6M8.7 12c2.2 0 2.8 4.5 6.2 4.5h3.6\" "
               "fill=\"none\" stroke=\"#fff\" stroke-width=\"2\" stroke-linecap=\"round\"/>"
               "<path d=\"M16.6 5.2l2.4 2.3-2.4 2.3M16.6 14.2l2.4 2.3-2.4 2.3\" fill=\"none\" "
               "stroke=\"#fff\" stroke-width=\"2\" stroke-linecap=\"round\" "
               "stroke-linejoin=\"round\"/>";
    }
    if (id == "mistral") {
        // Its pixel "M" in yellow-to-red bands.
        return "<rect width=\"24\" height=\"24\" rx=\"6\" fill=\"#111113\"/>"
               "<g fill=\"#FFD800\"><rect x=\"4.5\" y=\"4.5\" width=\"3\" height=\"3\"/>"
               "<rect x=\"16.5\" y=\"4.5\" width=\"3\" height=\"3\"/></g>"
               "<g fill=\"#FFAF00\"><rect x=\"4.5\" y=\"7.5\" width=\"3\" height=\"3\"/>"
               "<rect x=\"7.5\" y=\"7.5\" width=\"3\" height=\"3\"/>"
               "<rect x=\"13.5\" y=\"7.5\" width=\"3\" height=\"3\"/>"
               "<rect x=\"16.5\" y=\"7.5\" width=\"3\" height=\"3\"/></g>"
               "<rect x=\"4.5\" y=\"10.5\" width=\"15\" height=\"3\" fill=\"#FF8205\"/>"
               "<g fill=\"#FA500F\"><rect x=\"4.5\" y=\"13.5\" width=\"3\" height=\"3\"/>"
               "<rect x=\"10.5\" y=\"13.5\" width=\"3\" height=\"3\"/>"
               "<rect x=\"16.5\" y=\"13.5\" width=\"3\" height=\"3\"/></g>"
               "<g fill=\"#E10500\"><rect x=\"4.5\" y=\"16.5\" width=\"3\" height=\"3\"/>"
               "<rect x=\"16.5\" y=\"16.5\" width=\"3\" height=\"3\"/></g>";
    }
    if (id == "key") {
        // (The wizard's "another key" path.)
        return "<rect width=\"24\" height=\"24\" rx=\"6\" fill=\"#3A3A3F\"/>"
               "<circle cx=\"8.6\" cy=\"12\" r=\"3.6\" fill=\"none\" stroke=\"#EDEDEA\" "
               "stroke-width=\"1.8\"/><path d=\"M12.2 12h7.6M16.8 12v3M19.8 12v2.4\" fill=\"none\" "
               "stroke=\"#EDEDEA\" stroke-width=\"1.8\" stroke-linecap=\"round\"/>";
    }
    if (id == "custom") {
        // A plug: any OpenAI-style server.
        return "<rect width=\"24\" height=\"24\" rx=\"6\" fill=\"#3A3A3F\"/>"
               "<path d=\"M9.5 4.5v3.5M14.5 4.5v3.5M7 8h10v3.2a5 5 0 0 1-10 0zM12 16.2v3.3\" "
               "fill=\"none\" stroke=\"#EDEDEA\" stroke-width=\"1.8\" stroke-linecap=\"round\" "
               "stroke-linejoin=\"round\"/>";
    }
    return nullptr;
}

// Flags and provider marks, from their SVG, cached per render target.
class FlagPainter {
   public:
    // A 3:2 flag in `rect`; a language without one gets a tile with its
    // code.
    void Draw(ID2D1RenderTarget* target,
              ID2D1SolidColorBrush* brush,
              IDWriteTextFormat* codeFont,
              std::string_view code,
              D2D1_RECT_F rect,
              D2D1_COLOR_F tone) {
        Use(target);
        ID2D1SvgDocument* document = Document(code);
        if (!document) {
            D2D1_COLOR_F fill = tone;
            fill.a *= 0.14f;
            brush->SetColor(fill);
            target->FillRoundedRectangle(D2D1::RoundedRect(rect, 2.5f, 2.5f), brush);
            std::wstring text = Utf8ToWide(code.substr(0, 2));
            CharUpperBuffW(text.data(), (DWORD)text.size());
            if (codeFont) {
                tone.a *= 0.8f;
                brush->SetColor(tone);
                codeFont->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                target->DrawText(text.c_str(), (UINT32)text.size(), codeFont, rect, brush);
                codeFont->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            }
            return;
        }
        D2D1_MATRIX_3X2_F old;
        target->GetTransform(&old);
        target->SetTransform(D2D1::Matrix3x2F::Scale((rect.right - rect.left) / 30,
                                                     (rect.bottom - rect.top) / 20) *
                             D2D1::Matrix3x2F::Translation(rect.left, rect.top) * old);
        m_context->DrawSvgDocument(document);
        target->SetTransform(old);
    }

    // A provider's square mark in `rect`.
    void DrawLogo(ID2D1RenderTarget* target, std::string_view id, D2D1_RECT_F rect) {
        Use(target);
        ID2D1SvgDocument* document = Document("logo/" + std::string(id));
        if (!document) {
            return;
        }
        D2D1_MATRIX_3X2_F old;
        target->GetTransform(&old);
        target->SetTransform(D2D1::Matrix3x2F::Scale((rect.right - rect.left) / 24,
                                                     (rect.bottom - rect.top) / 24) *
                             D2D1::Matrix3x2F::Translation(rect.left, rect.top) * old);
        m_context->DrawSvgDocument(document);
        target->SetTransform(old);
    }

    // With the render target.
    void Reset() {
        m_documents.clear();
        m_context.Reset();
        m_for = nullptr;
    }

   private:
    void Use(ID2D1RenderTarget* target) {
        if (target != m_for) {
            Reset();
            m_for = target;
            target->QueryInterface(__uuidof(ID2D1DeviceContext5), (void**)m_context.GetAddressOf());
        }
    }

    // A flag ("pt") or a provider's mark ("logo/groq").
    ID2D1SvgDocument* Document(std::string_view code) {
        const bool logo = code.starts_with("logo/");
        const char* body = logo ? ProviderLogoBody(code.substr(5)) : FlagBody(code);
        if (!m_context || !body) {
            return nullptr;
        }
        for (const auto& [language, document] : m_documents) {
            if (language == code) {
                return document.Get();
            }
        }
        const float width = logo ? 24 : 30;
        const float height = logo ? 24 : 20;
        const std::string svg =
            logo ? std::string("<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 24 24\" "
                               "width=\"24\" height=\"24\">") +
                       body + "</svg>"
                 : std::string("<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 30 20\" "
                               "width=\"30\" height=\"20\"><defs><clipPath id=\"c\"><rect "
                               "width=\"30\" height=\"20\" rx=\"3\"/></clipPath></defs><g "
                               "clip-path=\"url(#c)\">") +
                       body +
                       "</g><rect width=\"30\" height=\"20\" rx=\"3\" fill=\"none\" "
                       "stroke=\"#000\" stroke-opacity=\"0.25\" stroke-width=\"0.6\"/></svg>";
        ComPtr<ID2D1SvgDocument> document;
        ComPtr<IStream> stream;
        if (HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, svg.size())) {
            if (void* p = GlobalLock(memory)) {
                memcpy(p, svg.data(), svg.size());
                GlobalUnlock(memory);
            }
            if (FAILED(CreateStreamOnHGlobal(memory, TRUE, stream.GetAddressOf()))) {
                GlobalFree(memory);
            }
        }
        if (stream) {
            m_context->CreateSvgDocument(stream.Get(), D2D1::SizeF(width, height),
                                         document.GetAddressOf());
        }
        // (Kept even when null: not parsed again.)
        m_documents.push_back({std::string(code), document});
        return document.Get();
    }

    ID2D1RenderTarget* m_for = nullptr;
    ComPtr<ID2D1DeviceContext5> m_context;
    std::vector<std::pair<std::string, ComPtr<ID2D1SvgDocument>>> m_documents;
};

