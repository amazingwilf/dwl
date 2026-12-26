/* Taken from https://github.com/djpohly/dwl/issues/466 */
#define COLOR(hex)    { ((hex >> 24) & 0xFF) / 255.0f, \
                        ((hex >> 16) & 0xFF) / 255.0f, \
                        ((hex >> 8) & 0xFF) / 255.0f, \
                        (hex & 0xFF) / 255.0f }
/* appearance */
/* Hide the border of a lone tiled client. 0 = off, 1 = all tiling layouts, 2 = monocle only. */
static const int smartborders              = 1;
static const int sloppyfocus               = 0;  /* focus follows mouse */
static const int bypass_surface_visibility = 0;  /* 1 means idle inhibitors will disable idle tracking even if it's surface isn't visible  */
static const char *floatposdefault          = "50% 50% 75% 75%";
static const int smartgaps                  = 1;  /* no outer gaps for a single tiled client */
static const int monoclegaps                = 0;  /* respect outer gaps in monocle */
static const unsigned int gappih            = 10; /* horizontal inner gap (between rows) */
static const unsigned int gappiv            = 10; /* vertical inner gap (between columns) */
static const unsigned int gappoh            = 10; /* horizontal outer gap (top/bottom) */
static const unsigned int gappov            = 10; /* vertical outer gap (left/right) */
static const unsigned int borderpx         = 2;  /* border pixel of windows */
static const unsigned int snap             = 32; /* snap pixel */
static const float rootcolor[]             = COLOR(0x222222ff);
static const float bordercolor[]           = COLOR(0x444444ff);
static const float focuscolor[]            = COLOR(0x61afefff);
static const float floatbordercolor[]      = COLOR(0x444444ff); /* unfocused floating */
static const float floatfocuscolor[]       = COLOR(0xc678ddff); /* focused floating */
static const float scratchfocuscolor[]     = COLOR(0x98c379ff); /* focused scratchpad */
static const float urgentcolor[]           = COLOR(0xff0000ff);
static const float fullscreen_bg[]         = {0.0f, 0.0f, 0.0f, 1.0f}; /* You can also use glsl colors */
static const char *cursor_theme            = "Mocu-White-Right";
static const char cursor_size[]            = "30"; /* Make sure it's a valid integer, otherwise things will break */
static int enableautoswallow = 1; /* enables autoswallowing newly spawned clients */
static float swallowborder = 1.0f; /* add this multiplied by borderpx to border when a client is swallowed */

/* rounded corners, shadows and blur, see scenefx */
static const int corner_radius             = 8;  /* radius of the corners of window contents, 0 disables them */
static const int corner_radius_only_floating = 0; /* 1 means only floating windows have rounded corners */
static const int shadow_sigma              = 20; /* blur sigma and size of window shadows, 0 disables them */
static const float shadow_color[]          = COLOR(0x00000080);
/* blur behind translucent windows. Set num_passes to 0 to disable it */
static const struct blur_data blur_data    = { .num_passes = 2, .radius = 5, .noise = 0.02f,
                                               .brightness = 0.9f, .contrast = 0.9f, .saturation = 1.1f };
 


enum {
    VIEW_L = -1,
    VIEW_R = 1,
    SHIFT_L = -2,
    SHIFT_R = 2,
} RotateTags;

/* tagging - TAGCOUNT must be no greater than 31 */
#define TAGCOUNT (9)

/* logging */
static int log_level = WLR_ERROR;

/* Autostart */
static const char *const autostart[] = {
	"swaybg", "-i", "/usr/share/backgrounds/image18.png", "-m", "fill", NULL,
	"waybar", NULL,
	NULL /* terminate */
};

static const Rule rules[] = {
/* Optional final floatpos field, in logical pixels including borders.
 * Percent positions specify the centre within the usable monitor area.
 * The last non-NULL specification wins for matching floating clients. */
	/* { "my-app", NULL, 0, 1, -1, "50% 50% 80% 70%" }, */
	/* { "my-app", NULL, 0, 1, -1, "20X 30Y 800W 600H" }, */
	/* app_id             title       tags mask     isfloating   monitor  floatpos            scratchkey  isterm   noswallow          */
	{ "foot",             NULL,       0,            0,           -1,      NULL,                0,         1,       0    }, 
	{ "nwg-look",         NULL,       0,            1,           -1,      "50% 50% -1h -1w ",  0,         0,       0    }, 
	{ "firefox",          NULL,       1 << 1,       0,           -1,      NULL,                0,         0,       0    }, 
	{ "spterm",           NULL,       0,            1,           -1,      "50% 50% 80% 80%",  't',        0,       0    }, 
};

/* layout(s) */
#define FORCE_VSPLIT 1 /* nrowgrid: two clients side by side */
static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "\ue000",      tile },
	{ "\ue00E",      NULL },    /* no layout function means floating behavior */
	{ "\ue001",      monocle },
	{ "\ue003",      spiral },
	{ "\ue004",      dwindle },
	{ "\ue002",      deck },
	{ "\ue00C",      bstack },
	{ "\ue00D",      bstackhoriz },
	{ "\ue005",      grid },
	{ "\ue008",      nrowgrid },
	{ "\ue009",      horizgrid },
	{ "\ue00A",      gaplessgrid },
	{ "\ue006",      centeredmaster },
	{ "\ue007",      centeredfloatingmaster },
};

/* monitors */
/* (x=-1, y=-1) is reserved as an "autoconfigure" monitor position indicator
 * WARNING: negative values other than (-1, -1) cause problems with Xwayland clients due to
 * https://gitlab.freedesktop.org/xorg/xserver/-/issues/899 */
static const MonitorRule monrules[] = {
   /* name        mfact  nmaster scale layout       rotate/reflect                x    y
    * example of a HiDPI laptop monitor:
    { "eDP-1",    0.5f,  1,      2,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL,   -1,  -1 }, */
	{ NULL,       0.50f, 1,      2.5,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL,   -1,  -1 },
	/* default monitor rule: can be changed but cannot be eliminated; at least one monitor rule must exist */
};

/* keyboard */
static const struct xkb_rule_names xkb_rules = {
	/* can specify fields: rules, model, layout, variant, options */
	/* example:
	.options = "ctrl:nocaps",
	*/
	.layout = "gb",
};

static const int repeat_rate = 25;
static const int repeat_delay = 600;

/* Trackpad */
static const int tap_to_click = 1;
static const int tap_and_drag = 1;
static const int drag_lock = 1;
static const int natural_scrolling = 0;
static const int disable_while_typing = 1;
static const int left_handed = 0;
static const int middle_button_emulation = 0;
/* You can choose between:
LIBINPUT_CONFIG_SCROLL_NO_SCROLL
LIBINPUT_CONFIG_SCROLL_2FG
LIBINPUT_CONFIG_SCROLL_EDGE
LIBINPUT_CONFIG_SCROLL_ON_BUTTON_DOWN
*/
static const enum libinput_config_scroll_method scroll_method = LIBINPUT_CONFIG_SCROLL_2FG;

/* You can choose between:
LIBINPUT_CONFIG_CLICK_METHOD_NONE
LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS
LIBINPUT_CONFIG_CLICK_METHOD_CLICKFINGER
*/
static const enum libinput_config_click_method click_method = LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS;

/* You can choose between:
LIBINPUT_CONFIG_SEND_EVENTS_ENABLED
LIBINPUT_CONFIG_SEND_EVENTS_DISABLED
LIBINPUT_CONFIG_SEND_EVENTS_DISABLED_ON_EXTERNAL_MOUSE
*/
static const uint32_t send_events_mode = LIBINPUT_CONFIG_SEND_EVENTS_ENABLED;

/* You can choose between:
LIBINPUT_CONFIG_ACCEL_PROFILE_FLAT
LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE
*/
static const enum libinput_config_accel_profile accel_profile = LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE;
static const double accel_speed = 0.0;

/* You can choose between:
LIBINPUT_CONFIG_TAP_MAP_LRM -- 1/2/3 finger tap maps to left/right/middle
LIBINPUT_CONFIG_TAP_MAP_LMR -- 1/2/3 finger tap maps to left/middle/right
*/
static const enum libinput_config_tap_button_map button_map = LIBINPUT_CONFIG_TAP_MAP_LRM;

/* If you want to use the windows key for MODKEY, use WLR_MODIFIER_LOGO */
#define MODKEY WLR_MODIFIER_LOGO

#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                    KEY,            view,            {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL,  KEY,            toggleview,      {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_SHIFT, KEY,            tag,             {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT,KEY,toggletag,  {.ui = 1 << TAG} }

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static const char *termcmd[] = { "foot", NULL };
static const char *menucmd[] = { "wmenu-run", NULL };
static const char *togglebarcmd[] = { "pkill", "-SIGUSR1", "-x", "waybar", NULL };

static const char *sptermcmd[] = { "t", "foot", "-a", "spterm", NULL };

static const Key keys[] = {
	/* modifier                  key                  function          argument */
	{ MODKEY,                    XKB_KEY_space,       spawn,            {.v = menucmd} },
	{ MODKEY,                    XKB_KEY_Return,      spawn,            {.v = termcmd} },
	{ MODKEY,                    XKB_KEY_grave,      togglescratch,  {.v = sptermcmd } },
	{ MODKEY,                    XKB_KEY_b,           spawn,            {.v = togglebarcmd } },
	{ MODKEY,                    XKB_KEY_j,           focusstack,       {.i = +1} },
	{ MODKEY,                    XKB_KEY_k,           focusstack,       {.i = -1} },
	{ MODKEY,                    XKB_KEY_i,           incnmaster,       {.i = +1} },
	{ MODKEY,                    XKB_KEY_d,           incnmaster,       {.i = -1} },
	{ MODKEY,                    XKB_KEY_h,           setmfact,         {.f = -0.05f} },
	{ MODKEY,                    XKB_KEY_l,           setmfact,         {.f = +0.05f} },
	/* Gap controls: Ctrl modifier also works when MODKEY is Super.
	 * h/l: all; Shift+h/l: outer; y/o: inner; u/p: inner horizontal;
	 * Shift+u/p: inner vertical; Shift+y/o: outer horizontal;
	 * b/n: outer vertical; 0: toggle; Shift+0: reset. */
	{ MODKEY|WLR_MODIFIER_CTRL, XKB_KEY_h, incgaps, {.i = +1} },
	{ MODKEY|WLR_MODIFIER_CTRL, XKB_KEY_l, incgaps, {.i = -1} },
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_h, incogaps, {.i = +1} },
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_l, incogaps, {.i = -1} },
	{ MODKEY|WLR_MODIFIER_CTRL, XKB_KEY_y, incigaps, {.i = +1} },
	{ MODKEY|WLR_MODIFIER_CTRL, XKB_KEY_o, incigaps, {.i = -1} },
	{ MODKEY|WLR_MODIFIER_CTRL, XKB_KEY_u, incihgaps, {.i = +1} },
	{ MODKEY|WLR_MODIFIER_CTRL, XKB_KEY_p, incihgaps, {.i = -1} },
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_u, incivgaps, {.i = +1} },
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_p, incivgaps, {.i = -1} },
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_y, incohgaps, {.i = +1} },
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_o, incohgaps, {.i = -1} },
	{ MODKEY|WLR_MODIFIER_CTRL, XKB_KEY_b, incovgaps, {.i = +1} },
	{ MODKEY|WLR_MODIFIER_CTRL, XKB_KEY_n, incovgaps, {.i = -1} },
	{ MODKEY|WLR_MODIFIER_CTRL, XKB_KEY_0, togglegaps, {0} },
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_0, defaultgaps, {0} },
	{ MODKEY,                    XKB_KEY_q,           killclient,       {0} },
	{ MODKEY,                    XKB_KEY_t,           setlayout,        {.v = &layouts[0]} },
	{ MODKEY,                    XKB_KEY_f,           setlayout,        {.v = &layouts[1]} },
	{ MODKEY,                    XKB_KEY_m,           setlayout,        {.v = &layouts[2]} },
	{ MODKEY,                     XKB_KEY_s,            setlayout,        {.v = &layouts[3]} },
	{ MODKEY,                     XKB_KEY_w,            setlayout,        {.v = &layouts[4]} },
	{ MODKEY,                     XKB_KEY_r,            setlayout,        {.v = &layouts[5]} },
	{ MODKEY,                     XKB_KEY_b,            setlayout,        {.v = &layouts[6]} },
	{ MODKEY|WLR_MODIFIER_SHIFT,  XKB_KEY_b,            setlayout,        {.v = &layouts[7]} },
	{ MODKEY,                     XKB_KEY_g,            setlayout,        {.v = &layouts[8]} },
	{ MODKEY,                     XKB_KEY_n,            setlayout,        {.v = &layouts[9]} },
	{ MODKEY|WLR_MODIFIER_SHIFT,  XKB_KEY_n,            setlayout,        {.v = &layouts[10]} },
	{ MODKEY|WLR_MODIFIER_SHIFT,  XKB_KEY_g,            setlayout,        {.v = &layouts[11]} },
	{ MODKEY,                     XKB_KEY_c,            setlayout,        {.v = &layouts[12]} },
	{ MODKEY,                     XKB_KEY_v,            setlayout,        {.v = &layouts[13]} },
	{ MODKEY,                    XKB_KEY_Left,          rotatetags,     {.i = VIEW_L} },
	{ MODKEY,                    XKB_KEY_Right,          rotatetags,     {.i = VIEW_R} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Left,          rotatetags,     {.i = SHIFT_L} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Right,          rotatetags,     {.i = SHIFT_R} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_space,       togglefloating,   {0} },
	{ MODKEY,                    XKB_KEY_e,           togglefullscreen, {0} },
	{ MODKEY,                    XKB_KEY_a,           toggleswallow,    {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_A,           toggleautoswallow,{0} },
	{ MODKEY,                    XKB_KEY_0,           view,             {.ui = ~0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_0,           tag,              {.ui = ~0} },
	TAGKEYS(                     XKB_KEY_1,           0),
	TAGKEYS(                     XKB_KEY_2,           1),
	TAGKEYS(                     XKB_KEY_3,           2),
	TAGKEYS(                     XKB_KEY_4,           3),
	TAGKEYS(                     XKB_KEY_5,           4),
	TAGKEYS(                     XKB_KEY_6,           5),
	TAGKEYS(                     XKB_KEY_7,           6),
	TAGKEYS(                     XKB_KEY_8,           7),
	TAGKEYS(                     XKB_KEY_9,           8),
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_q,           quit,             {0} },

	/* Ctrl-Alt-Backspace and Ctrl-Alt-Fx used to be handled by X server */
	{ WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT,XKB_KEY_BackSpace, quit, {0} },
	/* Ctrl-Alt-Fx is used to switch to another VT, if you don't know what a VT is
	 * do not remove them.
	 */
#define CHVT(n) { WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT,XKB_KEY_F##n, chvt, {.ui = (n)} }
	CHVT(1), CHVT(2), CHVT(3), CHVT(4), CHVT(5), CHVT(6),
	CHVT(7), CHVT(8), CHVT(9), CHVT(10), CHVT(11), CHVT(12),
};

static const Button buttons[] = {
	{ MODKEY, BTN_LEFT,   moveresize,     {.ui = CurMove} },
	{ MODKEY, BTN_MIDDLE, togglefloating, {0} },
	{ MODKEY, BTN_RIGHT,  moveresize,     {.ui = CurResize} },
};

static const Axis axes[] = {
	/* example of volume control:
	{ MODKEY, AxisUp,   spawn, SHCMD("volume-up_EXAMPLE") },
	{ MODKEY, AxisDown, spawn, SHCMD("volume-down_EXAMPLE") }, */
	{ 0, 0, NULL, {0} },
	/* does nothing, but the array cannot be empty */
};
