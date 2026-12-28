#include "wbbk_event_dc.h"

const char *voice0[] = {"0035E001", "0035A030", "0035E002", "0035E003", "0035E004", "0035E005", "0035A031", "0035E006", "0035E007", "0035A032"};
const char *voice1[] = {"0035E008", "0035A033", "0035E009", "0035A031", "0035E010", "0035A034", "0035A035"};
const char *bookMinorDropVoices[] = {"0035A036", "0035A0370035A038"};
const char *bookDropPlayerVoices[] = {"0035A036", "0035A039", "0035A040", "0035A042"};
const char *bookDropCompanionVoices[] = {"0035E011", "0035E012", "0035E013", "0035E014"};
const char *bookDropReplies[] = {0, 0, 0, "0035A041"};
const char *voice4[] = {"0035E015", "0035E016", "0035A034", "0035E017"};
const char *voice5[] = {"0035E018", "0035A030", "0035E019", "0035A041", "0035E020", "0035E021"};
const char *voice6[] = {"0035E022", "0035E023", "0035E024", "0035E025", "0035E026", "0035E027", "0035E028", "0035E029", "0035E030", "0035E031", "0035A016"};
const char *voice7[] = {"0035E032", "0035E033", "0035E034", "0035E035", "0035E036"};
const char *voice8[] = {"0035E037", "0035E038", "0035E039", "0035E040", "0035E041"};
const char *voice9[] = {"0035E042", "0035E043", "0035E044", "0035E045", "0035E046"};
const char *voice10[] = {
    "0035A007", "0035A008", "0035A009", "0035A016", "0035A017", "0035A022", "0035A024", "0035A029", "0035A040", "0035A042", "0035A044", "0035A045"};
int PlayBookVoice(int sequence, int books) {
    int time = 0;
    switch (sequence) {
    case 0:
        CAMERA(2000);
        VOICE(voice0[0], 73);
        CAMERA(2001);
        VOICE(voice0[1], 38);
        CAMERA(2002);
        VOICE(voice0[2], 134);
        VOICE(voice0[3], 143);
        VOICE(voice0[4], 99);
        VOICE(voice0[5], 134);
        CAMERA(2001);
        VOICE(voice0[6], 47);
        CAMERA(2009);
        VOICE(voice0[7], 108);
        VOICE(voice0[8], 55);
        CAMERA(2003);
        VOICE(voice0[9], 47);
        break;
    case 1:
        CAMERA(2000);
        VOICE(voice1[0], 80);
        CAMERA(2001);
        VOICE(voice1[1], 50);
        CAMERA(2002);
        VOICE(voice1[2], 90);
        VOICE(voice1[3], 40);
        VOICE(voice1[4], 120);
        VOICE(voice1[5], 70);
        CAMERA(2003);
        VOICE(voice1[6], 40);
        break;
    case 2:
        {
            const char **lines = bookMinorDropVoices;
            int n = RANDOM(3);
            VOICE(*(const char **)((unsigned)lines + n * sizeof(*lines)), 90);
        }
        break;
    case 3: {
        int n = RANDOM(4);
        VOICE(bookDropPlayerVoices[n], 45);
        VOICE(bookDropCompanionVoices[n], 110);
        if (bookDropReplies[n]) {
            VOICE(bookDropReplies[n], 90);
        }
    } break;
    case 4:
        CAMERA(2000);
        VOICE(voice4[0], 47);
        VOICE(voice4[1], 161);
        CAMERA(2001);
        VOICE(voice4[2], 38);
        CAMERA(2002);
        VOICE(voice4[3], 38);
        break;
    case 5:
        CAMERA(2000);
        VOICE(voice5[0], 55);
        VOICE(voice5[1], 38);
        VOICE(voice5[2], 82);
        CAMERA(2001);
        VOICE(voice5[3], 47);
        CAMERA(2002);
        VOICE(voice5[4], 99);
        VOICE(voice5[5], 38);
        break;

    case 6:
        VOICE(voice6[10], 20);
        switch (books) {
        case 1:
        case 2:
        case 3:
        case 4:
            VOICE(voice6[RANDOM(2)], 90);
            break;
        case 5:
        case 6:
        case 7:
        case 8:
            VOICE(voice6[RANDOM(3) + 2], 90);
            break;
        case 9:
        case 10:
        case 11:
        case 12:
            VOICE(voice6[RANDOM(3) + 5], 90);
            break;
        case 13:
            VOICE(voice6[RANDOM(2) + 8], 90);
            break;
        }
        break;
    case 7:
        VOICE(voice7[RANDOM(5)], 90);
        break;
    case 8:
        FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(BOOK_SAI), 1);
        FTBL.DebugLogToFileRemoved("SetHighFaceModel\n");
        VOICE(voice8[RANDOM(5)], 90);
        break;
    case 9:
        FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(BOOK_SAI), 1);
        FTBL.DebugLogToFileRemoved("SetHighFaceModel\n");
        VOICE(voice9[RANDOM(5)], 90);
        break;
    case 10:
        VOICE(voice10[RANDOM(12)], 30);
        break;
    }
    return time;
}
