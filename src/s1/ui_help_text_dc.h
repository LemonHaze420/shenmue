#if !defined(__cplusplus) && !defined(SHENMUE_S1_UI_HELP_TEXT_DC_HPP)
#define SHENMUE_S1_UI_HELP_TEXT_DC_HPP
#include "shenmue_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S1
SHEN_INLINE SHEN_CONSTEXPR const char *helpPageText[65] = {
    "[Free Quest]@3^SReturn%% ^XNotebook@1 ^ZZoom% ^YItem@1 ^NLook%% ^WRun@1 ^AAction% ^CWalk@1 ^BCancel% ^BStop%",
    "[Search(Quest)]@3^SReturn%Use these commands to examine%various objects.%% ^APick Up@1 ^LZoom out% ^ Open@1 ^RZoom in% ^BCancel@1 ^NMove to the%@1 ^C   "
    "next object%",
    "[Investigate]@3^SReturn%Use these commands to examine the object.%% ^APick up@1 ^LZoom out% ^ Put down@1 ^RZoom in% ^BCancel@1 ^NLook%@1 ^CRotate%",
    "[NEO Darts]@3^SReturn%Compete by throwing darts to earn a high%score. Focus on the motion of the arm,%and press^Aat just the right moment to%throw the "
    "dart. 100\\ per game.%% ^AThrow the dart%%Darts is a sport started by English%soldiers during the War of the Roses.%",
    "[Excite QTE2]@3^SReturn%Press the controller button that%corresponds to the icon displayed within%the allotted time. You only have 3%chances, think you "
    "can do it? One%game costs 100\\. Give it a try now!%  Buttons used : ^C^A^B^X^Y%%Excite QTE is back with more excitement!%See if you can beat the high "
    "score!%",
    "[Billiards]@3^SReturn%From the overhead view, assess your%position and consider how to aim.%Press^Ato switch to close-up and%use the ^Cto fine-tune your "
    "aim.%Press^Bto return to the previous view.%Press^Ato shoot the cue ball.%Sink the 9 ball in the pocket to win.%",
    "[Capsule Toy Machine]@3^SReturn%There are a variety of toys available.%The fun lies in seeing what you can get!%100\\ per capsule%% ^APick up@1 ^LZoom "
    "out%@1 ^RZoom in%@1 ^NLook%@1 ^CRotate%",
    "[Jukebox]@3^SReturn%Enjoy your favorite BGM song. Choose%a tune you like from the 10 selections.%100\\ per tune.%% ^CSelect a tune@1 ^NLook%%@1 ^AEnter%",
    "[Telephone]@3^SReturn%Use these commands to make a phone call.%Position Ryo's finger on the number to%dial, and then press^A.%% ^CSelect a number@1 "
    "^ADial% ^ while the number@1 ^BCancel% ^ is flashing@1 ^XNotebook%",
    "[Pay Phone]@3^SReturn%Use these commands to make a phone call.%Position Ryo's finger on the number to%dial, and then press^A.%Each call costs 10\\.%% "
    "^CSelect a number@1 ^ADial% ^ while the number@1 ^BCancel% ^ is flashing@1 ^XNotebook%",
    "[Ryo's Room]@3^SReturn%% Save    : Save your game data to a file.% Setting : Check/Modify the game settings.% Sleep   : Replenish Ryo's power.% Training: "
    "Review/Modify Ryo's training.%%Sleep & Training only appear after 20:00.%",
    "[Save]@3^SReturn%Save your game data to a file.%A total of 3 files can be created.%% ^CFile selection@1 ^AEnter%@1 ^BCancel%",
    "[Setting]@3^SReturn%Check or modify the game settings.%% ^CSelect@1 ^A^BEnter%",
    "[Intensive Training]@3^SReturn%The bar graph indicates Ryo's skill level.%Red shows a move set for priority training.%Green shows the move set to "
    "Trigger^R.%Input commands when Ryo is facing right.%% ^CSelect@1 ^RZoom% ^AEnter@1 ^NRotate% ^XMove explanation% ^LToggle display@1 ^BReturn%",
    "[Move Instruction]@3^SReturn%Follow the instructions, and input the%commands for the move. Moves which Ryo%masters can be used during Free Battles.%% "
    "^CCommand@1 ^ALeg Move%@1 ^BThrow Move% ^VHint@1 ^XHand Move%@1 ^YGuard%",
    "[Practice]@3^SReturn%After exiting +Help+ or in a few minutes,%an AS asking +continue+ or +quit+ appears.%% ^LRun@1 ^ALeg Move% ^CWalk@1 ^BThrow Move% ^ "
    "Command@1 ^XHand Move%@1 ^YGuard% ^RSee All Moves%",
    "[Training]@3^SReturn%???%",
    "[System Menu]@3^SReturn%Examine items in Ryo's possession, modify%the game settings or execute +Resume+.%% ^CMove cursor@1 ^A^YEnter%@1 ^B^ Return%",
    "[Item]@3^SReturn%Use these commands to examine objects.%You can also zoom in and zoom out.%% ^LZoom out@1 ^BReturn% ^RZoom in% ^CRotate%%In some "
    "situations you can use^Aor^Y.%",
    "[Notebook]@3^SReturn%Information important to the game%progression appears in this notebook..%% ^CPrevious or@1 ^BReturn% ^   following page% ^CFirst "
    "page% ^CLast page%",
    "[Free Battle]@3^SReturn%% ^LRun@1 ^ALeg Move% ^CWalk@1 ^BThrow Move% ^ Command@1 ^XHand Move%@1 ^YGuard% ^RSet move%", "0",
    "[Motorcycle]@3^SReturn%% ^RAccelerator% ^LBrake% ^NSteering%%%Arrive at the harbor before the%R.TIME (remaining time)%reaches 0'00+.%",
    "[Forklift]@3^SReturn%% ^RMove forward@1 ^BChange% ^LMove back@1 ^   camera view% ^NSteering wheel%% ^XMap@1 ^ARaise/lower% ^YItem@1 ^   forklift%Place "
    "the crates within the white%dotted lines.%",
    "[Wristwatch]@3^SReturn%This ^T wristwatch keeps the exact time.%% ^ALight@1 ^BReturn%",
    "[Vending Machine]@3^SReturn%Select the drink of your choice.%100\\%% ^CSelect@1 ^ABuy%@1 ^BCancel%",
    "[Flashlight]@3^SReturn%Use the flashlight to light up dark areas.%To use, open the system menu and select%Press^Aagain to turn the flashlight off.%",
    "[QTE Title]@3^SReturn%Press the controller button that%corresponds to the icon displayed within%the allotted time.You only have 3%chances. One game costs "
    "100\\%%  Buttons used : ^A^B^X%%Punch down gloves as they move forward.%Think you can take on the champion?!%",
    "[Slot Machine]@3^SReturn%100\\ buys 20 tokens.%Remaining coins can be kept at the counter.%BET     : Bet%COIN    : Bet tokens%START   : Start%PAY OUT : "
    "Collect winnings%% ^CSelect@1 ^AEnter% ^XTotal Tokens@1 ^BReturn%",
    "[Observe]@3^SReturn%Use these commands to search and examine.%% ^APick up@1 ^LZoom out% ^ Put down@1 ^RZoom in% ^BCancel@1 ^NLook%@1 ^CLook%",
    "[Sneak into the Old Warehouse Area]%@3^SReturn%Find Warehouse No.8%without being caught by the security guards.%%You can hide by pressing^A%near objects "
    "and corners.%%You can check the number of the warehouse%by pressing^A.%",
    "[Modify Training / All Moves]@3^SReturn%Modify Ryo's method of training.%% ^CSelect@1 ^AEnter%@1 ^BCancel%%All moves: Practice all moves "
    "equally.%Benefits of this practice will be%distributed equally over all the%available moves.%",
    "[Modify Training / Hand Moves]@3^SReturn%Modify Ryo's method of training.%% ^CSelect@1 ^AEnter%@1 ^BCancel%%Hand moves: Practice will be focused on%hand "
    "moves. Hand moves will become more%effective compared to leg moves and%throw moves.%",
    "[Modify Training / Leg Moves]@3^SReturn%Modify Ryo's method of training.%% ^CSelect@1 ^AEnter%@1 ^BCancel%%Leg moves: Practice will be focused on%leg "
    "moves. Leg moves will become more%effective compared to hand moves and%throw moves.%",
    "[Modify Training / Throw Moves]@3^SReturn%Modify Ryo's method of training%% ^CSelect@1 ^AEnter%@1 ^BCancel%%Throw moves: Practice will be focused "
    "on%throw moves. Throw moves will become more%effective compared to hand moves and%leg moves.%",
    "[QTE]@3^SReturn%Press the controller button that%corresponds to the icon displayed%within the allotted time.%%  Buttons used : ^C^A^B^X^Y%%%QTE stands "
    "for%Quick Timer Event.%",
    "[AS: Action Selector]@3^SReturn%Use the^Cto select an action.%%% ^CEnter selection%",
    "[Arcade]@3^SReturn%To play an arcade game, position%Ryo in front of the game and press^A.%Each game is 100\\ per play.%% ^APlay the game.%",
    "[Conversation]@3^SReturn%If Ryo is able to converse with%someone, the^Aicon will appear in%the lower right corner.%% ^ASpeak@1 ^BSkip%",
    "[Ling Sha Hua]@3^SReturn%% ^CCamera@1 ^LZoom Out% ^NLight@1 ^RZoom In%% ^ASubtitles ON@1 ^BCancel%%Pure and naive.%Sha Hua is a mysterious young woman "
    "with%a deep and compassionate character.%",
    "[Ryo Hazuki]@3^SReturn%% ^CCamera@1 ^LZoom Out% ^NLight@1 ^RZoom In%% ^ASubtitles ON@1 ^BCancel%%A young man who has succeeded as master%to his father "
    "Iwao, the originator of%the Hazuki martial art style.%",
    "[Hong Xiu Ying]@3^SReturn%% ^CCamera@1 ^LZoom Out% ^NLight@1 ^RZoom In%% ^ASubtitles ON@1 ^BCancel%%This woman who harbors a strong love of%traditional "
    "Chinese culture, has eyes%that appear to conceal a tale of sorrow.%",
    "[Mark Kimberly]@3^SReturn%% ^CCamera@1 ^LZoom Out% ^NLight@1 ^RZoom In%% ^ASubtitles ON@1 ^BCancel%%This warm hearted and good natured%man works at the "
    "harbor as a%forklift operator.%",
    "[Conversation]@3^SReturn%If Ryo is able to converse with%someone, the^Aicon will appear in%the lower right corner.%% ^ASpeak%",
    "[Sneak into the Old Warehouse Area]%@3^SReturn%Find Warehouse No.8%without being caught by the security guards.%You can hide by pressing^A%near objects "
    "and corners.%You can check the number of the warehouse%by pressing^A%to write it on your map.%You can see the map by pressing^X.%",
    "[Hazuki House]@3^SReturn%Position Ryo in front of the bed and%press^Ato save the game or display%the game settings.%(Sleep/Training only appear after "
    "20:00)%%Ryo returns here at night%to sleep.%",
    "@3^SReturn%When near certain objects, holding%Trigger^Zwill cause the viewpoint%to lock onto that object. If^Acan be%pressed, an action such as picking "
    "up,%opening, etc., will be executed. Use%these commands to investigate many%things anywhere.%",
    "[Darts Seven]@3^SReturn%100\\ per game. Press^Ato throw the dart.%Exceed 120 points to go to the 2nd stage.%Exceed 240 points in the 2nd stage%to go on "
    "to the 3rd stage.%% Bull's-eye red center      : 50 points% Bull's-eye green perimeter : 25 points% Outer red/green line       : Double% Inner red/green "
    "line       : Triple%",
    "[Chai]@3^SReturn%% ^CCamera@1 ^LZoom Out% ^NLight@1 ^RZoom In%% ^ASubtitles ON@1 ^BCancel%%Lurking in dark shadows, Chai spies%on all with beastly "
    "eyes.%No one is aware of his background.%",
    "[Keizo Oishi]@3^SReturn%% ^CCamera@1 ^LZoom Out% ^NLight@1 ^RZoom In%% ^ASubtitles ON@1 ^BCancel%%An antique shop owner with an extensive%knowledge "
    "backed by experience, his words%reveal a wealth of information.%",
    "[Nozomi Harasaki]@3^SReturn%% ^CCamera@1 ^LZoom Out% ^NLight@1 ^RZoom In%% ^ASubtitles ON@1 ^BCancel%%A cheerful and liberated character,%Nozomi "
    "maintains an iron strong will.%At who do her shining eyes gaze?%",
    "[Martial Arts Moves scroll]@3^SReturn%The bar graph indicates Ryo's skill level.%Red indicates a priority move for training.%Green indicates the move set "
    "to Trigger^R.%Input commands when Ryo is facing right.%% ^CSelect@1 ^RZoom% ^ASet move@1 ^NRotate% ^XMove explanation% ^LToggle display@1 ^BReturn%",
    "[Space Harrier]@3^SReturn%Evade enemy fire and%attack by shooting them down.%% ^N^ ^ ^ Move% ^A^B^X^YShoot%%Press^Bon the title screen to quit.%Remaining "
    "credits will be returned in cash.%",
    "[Hang On]@3^SReturn%Drive the motorcycle and pass the%checkpoints within the allotted time.%% ^NSteering@1 ^RAccelerator%@1 ^LBrake%%Press^Bon the title "
    "screen to quit.%Remaining credits will be returned in cash.%",
    "[Fortune-telling]@3^SReturn%Have Ryo's fortune told via a crystal ball.%Each fortune costs 300\\.%% Future : Foretells Ryo's near future.% Clue   : "
    "Reveals a game hint.% Gamble : Reveals Ryo's lucky numbers.%",
    "[Sparring]@3^SReturn %Have Ryo experiment newly mastered moves.%% ^LRun@1 ^ALeg Move% ^CWalk@1 ^BThrow Move% ^ Command@1 ^XHand Move%@1 ^YGuard% ^RSet "
    "Move%",
    "@3^SReturn%Here Ryo can shop for various items.%Zoom in to lock-on to an item and press^A.%Select +Buy+ or +Don't Buy+ from the AS.%%Buy Shenmue goods or "
    "bring in a winning%can from a vending machine to earn a chance%at the store raffle drawing.%",
    "@3^SReturn%Here Ryo can shop for various items.%Zoom in to lock-on to an item, and then%press^Ato display the AS selection.%Select whether to +Buy+ or "
    "+Don't%Buy+ the item.%",
    "[Prize Selection]@3^SReturn%Select the prize that you want.%% ^CSelect@1 ^AEnter%",
    "[Vending Machine]@3^SReturn%Select the drink you recommend.%Each drink costs 100\\.%% ^CSelect@1 ^ABuy%",
    "[All Moves Scroll]@3^SReturn%Commands are valid when Ryo's facing right%and his opponent is to the right Reverse%commands when necessary. The green "
    "box%indicates the move pre-set to Trigger^R%% ^CSelect@1 ^RZoom% ^AMove explanation@1 ^NRotate%% ^LToggle display@1 ^BReturn%",
    "[Collection]@3^SReturn%Check or examine the collection items%that Ryo has amassed throughout the game.%When the number of items exceeds 85,%use "
    "Trigger^L/^Rto toggle windows.%% ^CMove the cursor@1 ^A^YLook%%@1 ^B^ Return%",
    "[Cassette]@3^SReturn%Examine the cassette%tapes Ryo has obtained.%% ^CMove the cursor@1 ^A^YLook%%@1 ^B^ Return%",
    "[Bus Stop]@3^SReturn%When the bus arrives at the bus stop,%press^Ato have Ryo get on the bus.%The bus fare is 160\\.%% ^AGet on the bus.%",
    "[Cassette]@3^SReturn%Have Ryo play a cassette tape.%%% ^CMove the cursor@1 ^A^YPlayback%%@1 ^B^ Return%"};

#endif

#endif
