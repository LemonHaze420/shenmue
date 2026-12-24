#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_WZOG_DC_HPP)
#define SHENMUE_S1_TASK_WZOG_DC_HPP
#include "shenmue_dc.h"
#include "s1/ui_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S1
struct MovesMenuEntry {
    const char *name;
    const char *englishName;
    int32_t command;
};

SHEN_INLINE constexpr MovesMenuEntry kMovesMenuHand[19] = {{"\xc8\xcc\xef\xa1", "Tiger Knuckle", 0}, {"\xce\xf8\xcf\xad\xc8\xc8\xb1\xd1", "Elbow Slam", 1},
    {"\xef\xa5\xb1\xe0\xef\xa1", "Twist Knuckle", 2}, {"\xed\xd1\xcc\xe1\xcd\xd8\xec\xa4", "Elbow Assault", 3},
    {"\xc8\xc7\xb1\xe0\xef\xa1", "Upper Knuckle", 4}, {"\xc8\xc6\xcd\xb5\xb0\xf8", "Sleeve Strike", 5}, {"\xcb\xc6\xcb\xbb\xcd\xb5\xb0\xf8", "Rain Thrust", 6},
    {"\xc6\xc9\xcf\xad", "Big Wheel", 7}, {"\xca\xeb\xcf\xab\xca\xde", "TwinHandWaves", 8}, {"\xc6\xb2\xc9\xe5", "Backfist Willow", 9},
    {"\xcc\xf2\xcf\xb4\xe3\xaa", "AvalancheLance", 10}, {"\xcd\xf8\xe3\xa5\xdd\xb5", "KatanaMistSlash", 11}, {"\xe3\xa4\xcc\xf5", "Mistral Flash", 12},
    {"\xce\xc1\xd3\xcc\xcd\xb5\xb0\xf8", "Pit Blow", 1}, {"\xca\xd8\xb2\xd7\xca\xce\xb2\xd9", "Double Blow", 8},
    {"\xcb\xad\xcb\xa9\xc9\xe7\xc9\xe5", "Swallow Flip", 13}, {"\xc8\xa9\xc8\xa2\xce\xb8", "Rising Flash", 14}, {"\xca\xeb\xc7\xf6", "Twin Blades", 15},
    {"\xc5\xfa\xc5\xf5", "Stab Armor", 16}};
SHEN_INLINE constexpr MovesMenuEntry kMovesMenuLeg[18] = {{"\xc7\xe4\xc7\xe3\xd3\xcc\xcf\xaa\xb1\xe0", "Crescent Kick", 0},
    {"\xc7\xdd\xb3\xfa\xcf\xaa\xb1\xe0", "Trample Kick", 1}, {"\xc9\xd6\xb0\xf7\xe3\xa4", "SideReaperKick", 2},
    {"\xc7\xc1\xc8\xc7\xb1\xe0", "AgainstCascade", 3}, {"\xcb\xb4\xcb\xb3\xcb\xb1\xb1\xe0", "Surplice Slash", 4},
    {"\xcb\xae\xcf\xaa\xb1\xe0", "Thunder Kick", 5}, {"\xc7\xba\xcd\xfc\xcb\xb9\xb1\xc4", "HoldAgainstLeg", 6}, {"\xc8\xcc\xc6\xaf", "Brutal Tiger", 7},
    {"\xc6\xab\xd3\xcc", "Dark Moon", 8}, {"\xcf\xb2\xcc\xf5", "Cyclone Kick", 9}, {"\xcc\xf5\xcf\xad", "Windmill", 10},
    {"\xcb\xad\xcb\xa9\xc6\xcf\xe2\xbb", "Swallow Dive", 2}, {"\xca\xf4\xca\xf2\xb2\xcb\xb2\xd4\xb2\xd5", "Tornado Kick", 11},
    {"\xd9\xdd\xb1\xe0\xcf\xaa\xb1\xe0", "Nothing Skill", 6}, {"\xcb\xa9\xcc\xf5", "Crawl Cyclone", 12}, {"\xc6\xe6\xc6\xdc\xc6\xda", "Mud Spider", 13},
    {"\xc5\xde\xcb\xad\xc5\xdb\xd9\xdd", "TwinSwallowLeap", 14}, {"\xc9\xd8\xc6\xa1\xb1\xe0", "Shadow Reaper", 15}};
SHEN_INLINE constexpr MovesMenuEntry kMovesMenuThrow[14] = {{"\xcd\xa4\xcd\xa2\xb0\xf7\xcd\xc0\xb1\xa1", "Overthrow", 0},
    {"\xc9\xd6\xb0\xf7\xc5\xd6", "Sweep Throw", 1}, {"\xdd\xd6\xcd\xc0\xb1\xa1", "Vortex Throw", 2}, {"\xdd\xb5\xd9\xdd\xb1\xe0", "Mist Reaper", 3},
    {"\xcc\xd9\xcc\xa3\xcc\xb3\xb1\xbd", "Demon Drop", 4}, {"\xca\xf2\xb0\xf8\xc5\xd4\xb1\xc4", "Shoulder Buster", 5},
    {"\xc5\xd2\xc5\xc7\xc5\xb9", "Tengu Drop", 6}, {"\xc6\xb2\xc4\xfc\xd3\xcc", "DarksideHazuki", 7}, {"\xc6\xb2\xcc\xb3\xb1\xbd", "BackTwistDrop", 8},
    {"\xc9\xd8\xc4\xe2", "Shadow Step", 9}, {"\xc4\xf5\xc4\xf1\xca\xeb", "Arm Break Fire", 10}, {"\xc8\xcc\xc4\xe2\xcc\xf2\xb1\xbd", "Tiger Storm", 11},
    {"\xc9\xd8\xe3\xa5", "Shadow Blade", 12}, {"\xc6\xa6\xd3\xcc", "Cross Charge", 13}};
extern const uint8_t kMovesMenuHandCommands[17][7];
extern const uint8_t kMovesMenuLegCommands[16][7];
extern const uint8_t kMovesMenuThrowCommands[14][7];
SHEN_INLINE SHEN_CONSTEXPR const char *kMovesMenuHandCommandText[17] = {"\xb0\xe9", "\xb0\xce\xb0\xe9", "\xb0\xd8\xb0\xe9", "\xb0\xce\xb0\xce\xb0\xe9",
    "\xb0\xd8\xb0\xd8\xb0\xe9", "\xb0\xce\xb0\xd8\xb0\xe9", "\xb0\xd8\xb0\xce\xb0\xe9", "\xb0\xe9\xb0\xe6\xb0\xed", "\xb0\xce\xb0\xe9\xb0\xe6\xb0\xed",
    "\xb0\xd8\xb0\xe9\xb0\xe6\xb0\xed", "\xb0\xce\xb0\xce\xb0\xe9\xb0\xe6\xb0\xed", "\xb0\xd8\xb0\xd8\xb0\xe9\xb0\xe6\xb0\xed", "\xb2\xb0\xb0\xe9",
    "\xb0\xd8\xb0\xe9\xb0\xed", "\xb0\xce\xb0\xd8\xb0\xd8\xb0\xe9", "\xb0\xd8\xb0\xce\xb0\xce\xb0\xe9", "\xb0\xce\xb0\xd8\xb0\xd8\xb0\xe9\xb0\xe6\xb0\xed"};
SHEN_INLINE SHEN_CONSTEXPR const char *kMovesMenuLegCommandText[16] = {"\xb0\xed", "\xb0\xce\xb0\xed", "\xb0\xd8\xb0\xed", "\xb0\xce\xb0\xce\xb0\xed",
    "\xb0\xd8\xb0\xd8\xb0\xed", "\xb0\xce\xb0\xd8\xb0\xed", "\xb0\xd8\xb0\xce\xb0\xed", "\xb0\xce\xb0\xd8\xb0\xe9\xb0\xe6\xb0\xed",
    "\xb0\xd8\xb0\xce\xb0\xe9\xb0\xe6\xb0\xed", "\xb2\xb0\xb0\xed", "\xb2\xb0\xb0\xe9\xb0\xe6\xb0\xed", "\xb0\xce\xb0\xce\xb0\xed\xb0\xed",
    "\xb0\xce\xb0\xd8\xb0\xd8\xb0\xed", "\xb0\xd8\xb0\xce\xb0\xce\xb0\xed", "\xb0\xd8\xb0\xce\xb0\xce\xb0\xe9\xb0\xe6\xb0\xed",
    "\xb2\xb0\xb4\xaa\xb0\xe6\xb0\xed"};
SHEN_INLINE SHEN_CONSTEXPR const char *kMovesMenuThrowCommandText[14] = {"\xb1\xef", "\xb0\xce\xb1\xef", "\xb0\xd8\xb1\xef", "\xb0\xce\xb0\xce\xb1\xef",
    "\xb0\xd8\xb0\xd8\xb1\xef", "\xb0\xce\xb0\xd8\xb1\xef", "\xb0\xd8\xb0\xce\xb1\xef", "\xb1\xf8\xb1\xef", "\xb2\xab\xb1\xef",
    "\xb0\xce\xb4\xaa\xb0\xe6\xb1\xef", "\xb0\xce\xb0\xd8\xb0\xd8\xb1\xef", "\xb0\xd8\xb0\xce\xb0\xce\xb1\xef\xb1\xef",
    "\xb0\xce\xb4\xaa\xb0\xe6\xb1\xef\xb0\xe9", "\xb0\xce\xb0\xce\xb4\xaa\xb0\xe6\xb1\xef"};
SHEN_INLINE SHEN_CONSTEXPR const char *kMovesHandDescriptions[19] = {
    "The Tiger Knuckle is a punch aimed  at the jinchu, a pressure point     located between the nose and        mouth",
    "This move delivers a downward       rotating blow from the forearm,     aimed at the opponent's collarbone",
    "Unlike the Elbow Slam, this blow    is thrown horizontally in a         sweeping hook",
    "The Elbow Assault targets the       center of the opponent's body       with a full-body rush",
    "A move where the practitioner       momentarily lowers, then raises     their body while swinging to strike the opponent in the jaw",
    "This move involves taking one step  forward with the rear leg and       punching at a mid-level target with the fist",
    "The Rain Thrust is a straight       punch aimed at a pressure point     on the right side of the opponent's neck",
    "The Big Wheel is a powerful         variation of the Elbow Slam.        Aimed at the opponent's             collarbone, it features a diagonal  blow "
    "struck once the practitioner   closes in",
    "This move involves advancing a step forward and striking the opponent's chest and jaw with the palm and     entire forearm. The impact creates  a "
    "shockwave that affects the        opponent's internal organs",
    "This is a surprise attack with a    spinning backfist. The spinning     motion increases the power          of the blow",
    "This move strikes the pit of the    opponent's stomach with an elbow    bent at an acute angle, similar to  a lance thrust.  Experts can do     this move "
    "while spinning, to evade  attacks",
    "The practitioner advances one step  with the forward leg and delivers a slashing blow to the opponent's     side with the side of the palm",
    "A move which utilizes the running   speed of the practitioner to delivera diagonal cutting blow to the area between the shoulder and the nape   of the "
    "neck",
    "This double punch begins with a     step forward and a mid-level strike with the leading fist, followed by  a second punch to the same target   with the "
    "other hand. Masters of     this move can add an elbow strike",
    "The practitioner firmly places one  palm forward on the enemy's body,   steels and slams the palm of the    free hand into the back of the      other "
    "hand in a devastating blow",
    "This advanced move from the Yang    Qing Style involves deflecting the  opponent's attack, and kicking the  opponent's legs at the same time.   It is a "
    "closely kept secret, and    not easily mastered",
    "After lowering their body           momentarily, the practitioner then  springs upward to deliver a blow    to the opponent's chin",
    "The practitioner lands a chop to    the opponent's neck using the sides of the open hands. When this        technique is mastered, the          "
    "practitioner can repeat the attack  after the initial strike",
    "Iwao Hazuki learned this move in    China. The practitioner strikes a   penetrating blow with the palms     using power from a twist of the     back. "
    "Experts can make the blow evenmore powerful by stepping in deeper"};
SHEN_INLINE SHEN_CONSTEXPR const char *kMovesLegDescriptions[18] = {
    "The Crescent Kick is unleashed like an upward sword-stroke, aimed at    the opponent's head",
    "This move is similar to a so-called front kick, but is delivered using  the entire underside of the foot    in a stamping action while          targeting "
    "the vital organs in the   torso",
    "This is a low, decisive kick aimed  at the outside of the opponent's    knee",
    "In this flying knee move, the       practitioner leaps upward to kick   while restraining the opponent with both hands. Masters of this move    can "
    "increase its destructive power",
    "This back roundhouse kick strikes   in a downward motion diagonally     across the opponent's body. The     path of the kick resembles the      surplice "
    "worn by Buddhist monks",
    "This kick begins as a high outside  spin kick, but ends as a heel drop. The path of the kick is compact,    and those who master the move       can "
    "follow a middle kick with this  technique",
    "This move involves using the power  of the forward leg to deliver a low to mid-level kick to the opponent",
    "This is a high-speed reverse        roundhouse kick. Those who have     not yet mastered the move usually   find themselves off balance when    they "
    "miss, but experts can recover  with ease",
    "A kick delivered while flipping     forward in mid-air, this is one of  the more unusual moves in the       Hazuki style. Experts leave no      openings "
    "for an attack after the    execution of this move",
    "This flying back roundhouse kick    is powerful, due to the jump and    rotation, but is also easy to dodge.Masters of the move can jump        higher to "
    "kick",
    "A flying back kick, this powerful   move aims a diagonally slicing kick at the base of the opponent's neck",
    "This move from the Yang Qing Style  is reminiscent of Taekwondo. The    initial kick is a feint, and after  the opponent is lured in, the       "
    "practitioner intercepts with        the heel drop",
    "A daring move which uses the        spinning momentum from the          first spin kick to spin again and   deliver a powerful second kick",
    "Nothing Skill Information",
    "With this move the practitioner     Crouches and spins around rapidly   on the pivot leg while using        the other leg to sweep out the      "
    "opponent's legs",
    "With this move, the practitioner    slides toward the opponent, and     kicks upward with the leg, aiming   for the abdomen. Experts can also   aim for "
    "the jaw",
    "A simple flying kick, but in the    hands of an expert, a heel drop can be added after landing from the     first kick",
    "While running, the practitioner     suddenly slides forward along the   ground to sweep the feet out from   under the opponent. Experts can     twist to "
    "make the attack stronger"};
SHEN_INLINE SHEN_CONSTEXPR const char *kMovesThrowDescriptions[14] = {
    "With this move, the practitioner    takes the opponent's arm and lowers the body while grabbing the         opponent's collar, lifting the      opponent "
    "over the back and throwing",
    "This throw move involves quickly    turning and pulling the opponent's  collar, then using the leg to sweep the opponent's inner thigh upwards  to throw. "
    "In Judo, this move is     called |uchimata+",
    "In this so-called sacrifice throw,  similar to the Judo technique of    the same name, in which the         practitioner falls backward to      throw the "
    "opponent overhead to the  rear",
    "With this move the practitioner     grabs the opponent's neck and pulls forward and down while reaping the  legs back and up, effectively       applying "
    "power in the opposite      directions to the upper and lower   body",
    "The practitioner uses an armlock    to throw the opponent while         flipping forward in mid-air during  the throw to land on top of the     opponent",
    "As the opponent attempts a strike,  the practitioner grasps the arm and executes an armlock to pin.         A common technique in older styles  of "
    "jujitsu, execution of this move  varies from style to style",
    "This dynamic move involves          lowering the body to grasp the      opponent's leg, lifting the         opponent onto their shoulders       and then "
    "dropping them headfirst    by toppling over sideways",
    "This move involves closing in on    the opponent's side and throwing    down while turning 180 degrees.     This technique is one of the major  Hazuki "
    "throws, and dates back to    the early days of the style",
    "Similar to the back drop move used  in pro wrestling, it has been       adapted to make it more difficult   to defend against. The throw is     executed "
    "with a twist toward the    rear",
    "This move involving the evasion of  an opponent's attack while moving   behind to attack from the blind     spot",
    "A complex move that damages the     opponent's arms in multiple areas   simultaneously. When executed by    one who has mastered the technique, the "
    "opponent is left wondering what happened to them",
    "The practitioner momentarily        crouches to gather strength before  aggressively lunging into the       opponent. Experts can add a         shoulder "
    "strike after the initial   impact",
    "This move is an extension of the    Shadow Step. After slipping into    the opponent's blind spot, the      practitioner strikes the back of    the neck",
    "This is a combined defensive        and offensive move where the        practitioner evades an opponent's   attack diagonally, then moves in    for an "
    "elbow strike"};

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/hlib_dc.h"

struct MovesMenuEntry {
    const char *name;
    int16_t commandIndex;
    uint16_t retained06;
};

struct MovesListPosition {
    float x;
    float y;
    float targetX;
    float speed;
    int16_t page;
    int16_t pageCount;
    int16_t blinkFrames;
    int16_t itemCount;
    uint8_t direction;
};


SHEN_ATTR(gnu::used)
SHEN_INLINE constexpr MovesMenuEntry kMovesMenuHand[16] = {
    { "\xce\xce\xcd\xdf\xcd\xb5\xb0\xf8\xa1\xa1\xa1\xa1",  0,  0},
    { "\xcf\xc0\xcf\xc7\xcf\xbf\xb0\xf8\xa1\xa1\xa1\xa1",  1,  0},
    { "\xef\xa5\xb1\xe0\xef\xa1\xa1\xa1\xa1\xa1\xa1\xa1",  2,  0},
    { "\xed\xd1\xcc\xe1\xcd\xd8\xec\xa4\xa1\xa1\xa1\xa1",  3,  0},
    { "\xea\xa4\xcf\xbf\xb0\xf8\xa1\xa1\xa1\xa1\xa1\xa1",  4,  0},
    { "\xcb\xba\xcf\xbf\xb0\xf8\xa1\xa1\xa1\xa1\xa1\xa1",  5,  0},
    { "\xcb\xc6\xcb\xbb\xcd\xb5\xb0\xf8\xa1\xa1\xa1\xa1",  6,  0},
    { "\xe5\xa4\xe4\xae\xce\xaf\xb1\xe0\xa1\xa1\xa1\xa1",  7,  0},
    { "\xca\xeb\xca\xe7\xca\xde\xa1\xa1\xa1\xa1\xa1\xa1",  8,  0},
    { "\xd8\xc0\xcd\xc6\xcd\xf1\xb1\xd1\xa1\xa1\xa1\xa1",  9,  0},
    { "\xcc\xf2\xcf\xb4\xe3\xaa\xa1\xa1\xa1\xa1\xa1\xa1",  10,  0},
    { "\xcd\xf8\xe3\xa5\xe3\xa4\xa1\xa1\xa1\xa1\xa1\xa1",  11,  0},
    { "\xce\xb8\xe3\xaa\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1",  12,  0},
    { "\xce\xc1\xd3\xcc\xcd\xb5\xb0\xf8\xa1\xa1\xa1\xa1",  1,  0},
    { "\xca\xd8\xb2\xd7\xca\xce\xb2\xd9\xa1\xa1\xa1\xa1",  8,  0},
    { "\xcb\xad\xcb\xa9\xb0\xaa\xc9\xe5\xa1\xa1\xa1\xa1",  13,  0}};

SHEN_ATTR(gnu::used)
SHEN_INLINE constexpr MovesMenuEntry kMovesMenuLeg[13] = {
    { "\xcc\xf3\xb1\xbd\xcf\xaa\xb1\xe0\xa1\xa1\xa1\xa1",  0,  0},
    { "\xcd\xb5\xb0\xf8\xcf\xaa\xb1\xe0\xa1\xa1\xa1\xa1",  1,  0},
    { "\xcb\xb9\xb1\xc4\xcd\xfc\xa1\xa1\xa1\xa1\xa1\xa1",  2,  0},
    { "\xce\xf8\xcc\xb1\xe2\xbb\xa1\xa1\xa1\xa1\xa1\xa1",  3,  0},
    { "\xcb\xb4\xcb\xb3\xcb\xb1\xb1\xe0\xa1\xa1\xa1\xa1",  4,  0},
    { "\xcb\xae\xcc\xb3\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1",  5,  0},
    { "\xcd\xfc\xe3\xa5\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1",  6,  0},
    { "\xcc\xf5\xcf\xad\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1",  7,  0},
    { "\xcc\xe3\xcc\xdf\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1",  8,  0},
    { "\xcf\xb2\xcc\xf5\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1",  9,  0},
    { "\xc9\xdd\xe3\xa4\xc2\xdf\xa1\xa1\xa1\xa1\xa1\xa1",  10,  0},
    { "\xcb\xad\xcb\xa9\xcc\xa1\xcb\xa2\xe2\xbb\xa1\xa1",  2,  0},
    { "\xca\xf4\xca\xf2\xb2\xcb\xb2\xd4\xb2\xd5\xa1\xa1",  11,  0}};

SHEN_ATTR(gnu::used)
SHEN_INLINE constexpr MovesMenuEntry kMovesMenuThrow[7] = {
    { "\xcd\xa4\xcd\xa2\xb0\xf7\xcd\xc0\xb1\xa1\xa1\xa1",  0,  0},
    { "\xdf\xee\xe0\xa5\xb1\xc4\xa1\xa1\xa1\xa1\xa1\xa1",  1,  0},
    { "\xdd\xd6\xcd\xc0\xb1\xa1\xa1\xa1\xa1\xa1\xa1\xa1",  2,  0},
    { "\xdd\xb5\xd9\xdd\xb1\xe0\xa1\xa1\xa1\xa1\xa1\xa1",  3,  0},
    { "\xcc\xd9\xcc\xa3\xcc\xb3\xb1\xbd\xa1\xa1\xa1\xa1",  4,  0},
    { "\xcd\xe2\xcd\xc0\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1",  5,  0},
    { "\xd8\xe9\xcc\xb3\xb1\xbd\xa1\xa1\xa1\xa1\xa1\xa1",  6,  0}};

SHEN_ATTR(gnu::used)
SHEN_INLINE SHEN_CONSTEXPR const char *kMovesMenuHandCommands[14] = {"\xb0\xe9\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1",
    "\xb0\xce\xb0\xe9\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1", "\xb0\xd8\xb0\xe9\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1", "\xb0\xce\xb0\xce\xb0\xe9\xa1\xa1\xa1\xa1\xa1\xa1",
    "\xb0\xd8\xb0\xd8\xb0\xe9\xa1\xa1\xa1\xa1\xa1\xa1", "\xb0\xce\xb0\xd8\xb0\xe9\xa1\xa1\xa1\xa1\xa1\xa1", "\xb0\xd8\xb0\xce\xb0\xe9\xa1\xa1\xa1\xa1\xa1\xa1",
    "\xb0\xe9\xb0\xe6\xb0\xed\xa1\xa1\xa1\xa1\xa1\xa1", "\xb0\xce\xb0\xe9\xb0\xe6\xb0\xed\xa1\xa1\xa1\xa1", "\xb0\xd8\xb0\xe9\xb0\xe6\xb0\xed\xa1\xa1\xa1\xa1",
    "\xb0\xce\xb0\xce\xb0\xe9\xb0\xe6\xb0\xed\xa1\xa1", "\xb0\xd8\xb0\xd8\xb0\xe9\xb0\xe6\xb0\xed\xa1\xa1", "\xb2\xb0\xb0\xe9\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1",
    "\xb8\xe5\xb0\xe9\xb0\xed\xa1\xa1\xa1\xa1\xa1\xa1"};

SHEN_ATTR(gnu::used)
SHEN_INLINE SHEN_CONSTEXPR const char *kMovesMenuLegCommands[12] = {"\xb0\xed\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1",
    "\xb0\xce\xb0\xed\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1", "\xb0\xd8\xb0\xed\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1", "\xb0\xce\xb0\xce\xb0\xed\xa1\xa1\xa1\xa1\xa1\xa1",
    "\xb0\xd8\xb0\xd8\xb0\xed\xa1\xa1\xa1\xa1\xa1\xa1", "\xb0\xce\xb0\xd8\xb0\xed\xa1\xa1\xa1\xa1\xa1\xa1", "\xb0\xd8\xb0\xce\xb0\xed\xa1\xa1\xa1\xa1\xa1\xa1",
    "\xb0\xce\xb0\xd8\xb0\xe9\xb0\xe6\xb0\xed\xa1\xa1", "\xb0\xd8\xb0\xce\xb0\xe9\xb0\xe6\xb0\xed\xa1\xa1", "\xb2\xb0\xb0\xed\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1",
    "\xb2\xb0\xb0\xe9\xb0\xe6\xb0\xed\xa1\xa1\xa1\xa1", "\xb0\xce\xb0\xce\xb0\xed\xb0\xed\xa1\xa1\xa1\xa1"};

SHEN_ATTR(gnu::used)
SHEN_INLINE SHEN_CONSTEXPR const char *kMovesMenuThrowCommands[7] = {"\xb1\xef\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1",
    "\xb0\xce\xb1\xef\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1", "\xb0\xd8\xb1\xef\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1", "\xb0\xce\xb0\xce\xb1\xef\xa1\xa1\xa1\xa1\xa1\xa1",
    "\xb0\xd8\xb0\xd8\xb1\xef\xa1\xa1\xa1\xa1\xa1\xa1", "\xb1\xf8\xb1\xef\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1", "\xb2\xab\xb1\xef\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1"};

SHEN_ATTR(gnu::used)
SHEN_INLINE SHEN_CONSTEXPR const char kMovesMenuUnknownCommand[]  = "\xb0\xc6\xb0\xc9\xb0\xcb\xa1\xa1\xa1\xa1\xa1\xa1";
#define MOVES_MENU_SPRITES ((shen_name)(SHEN_NAME4('W', 'A', 'Z', '1')))

extern MovesListPosition g_movesListPosition;
extern int16_t g_movesListNames[64];
extern int16_t g_movesListCommands[64];
extern float g_movesListProgress[64];
extern int32_t g_movesMenuSprites[18];
extern ScreenSpaceParams g_movesMenuBackground;
extern ScreenSpaceParams g_movesListText;
extern ScreenSpaceFillParams g_movesListProgressBar;
extern ScreenSpaceFillParams g_movesListRule;
extern ScreenSpaceParams g_movesListCategory;
extern ScreenSpaceParams g_movesListArrow;
extern uint16_t g_trainingFocusRequest;

void WZOG_InitializeList();
void WZOG_DrawList(void *);
int32_t WZOG_Update();
void WZOG_Initialize();

#endif

#endif
