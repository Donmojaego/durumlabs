/* =========================================================================================

   This is an auto-generated file: Any edits you make may be overwritten!

*/

#pragma once

namespace BinaryData
{
    extern const char*   alu_png;
    const int            alu_pngSize = 624206;

    extern const char*   ecusson_ferme_png;
    const int            ecusson_ferme_pngSize = 551732;

    extern const char*   ecusson_ouvert_png;
    const int            ecusson_ouvert_pngSize = 1787093;

    extern const char*   fond_png;
    const int            fond_pngSize = 632453;

    extern const char*   galette_depliage_01_png;
    const int            galette_depliage_01_pngSize = 1569222;

    extern const char*   galette_depliage_02_png;
    const int            galette_depliage_02_pngSize = 2067925;

    extern const char*   galette_depliage_03_png;
    const int            galette_depliage_03_pngSize = 2921574;

    extern const char*   galette_fermee_png;
    const int            galette_fermee_pngSize = 1813514;

    extern const char*   galette_ouverte_png;
    const int            galette_ouverte_pngSize = 3411716;

    extern const char*   garniture_png;
    const int            garniture_pngSize = 504843;

    extern const char*   goutte_chorus_png;
    const int            goutte_chorus_pngSize = 46778;

    extern const char*   goutte_flanger_png;
    const int            goutte_flanger_pngSize = 46882;

    extern const char*   goutte_reverb_png;
    const int            goutte_reverb_pngSize = 47578;

    extern const char*   onglet_actif_png;
    const int            onglet_actif_pngSize = 55252;

    extern const char*   onglet_normal_png;
    const int            onglet_normal_pngSize = 53731;

    extern const char*   sauce_bresilienne_png;
    const int            sauce_bresilienne_pngSize = 72986;

    extern const char*   sauce_ketchup_png;
    const int            sauce_ketchup_pngSize = 70213;

    extern const char*   sauce_mayo_png;
    const int            sauce_mayo_pngSize = 60101;

    extern const char*   sauce_samourai_png;
    const int            sauce_samourai_pngSize = 73938;

    extern const char*   viande_adana_png;
    const int            viande_adana_pngSize = 57825;

    extern const char*   viande_kefta_png;
    const int            viande_kefta_pngSize = 80322;

    extern const char*   viande_pita_png;
    const int            viande_pita_pngSize = 84339;

    extern const char*   viande_vegan_png;
    const int            viande_vegan_pngSize = 86832;

    // Number of elements in the namedResourceList and originalFileNames arrays.
    const int namedResourceListSize = 23;

    // Points to the start of a list of resource names.
    extern const char* namedResourceList[];

    // Points to the start of a list of resource filenames.
    extern const char* originalFilenames[];

    // If you provide the name of one of the binary resource variables above, this function will
    // return the corresponding data and its size (or a null pointer if the name isn't found).
    const char* getNamedResource (const char* resourceNameUTF8, int& dataSizeInBytes);

    // If you provide the name of one of the binary resource variables above, this function will
    // return the corresponding original, non-mangled filename (or a null pointer if the name isn't found).
    const char* getNamedResourceOriginalFilename (const char* resourceNameUTF8);
}
