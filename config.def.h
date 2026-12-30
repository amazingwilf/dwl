/* Taken from https://github.com/djpohly/dwl/issues/466 */
#define COLOR(hex)	{ ((hex >> 24) & 0xFF) / 255.0f, \
					((hex >> 16) & 0xFF) / 255.0f, \
					((hex >> 8) & 0xFF) / 255.0f, \
					(hex & 0xFF) / 255.0f }

static const int sloppyfocus				= 0;
static const int bypass_surface_visibility	= 0;
static const unsigned int snap				= 32;
static const char *floatposdefault			= "50% 50% 75% 75%";

static const unsigned int gappih	= 10; 
static const unsigned int gappiv	= 10; 
static const unsigned int gappoh	= 10; 
static const unsigned int gappov	= 10; 
static const int smartgaps			= 1; 
static const int monoclegaps		= 0;

static const unsigned int borderpx	= 2;
static const int smartborders		= 1;

static const float rootcolor[]			= COLOR(0x222222ff);
static const float bordercolor[]		= COLOR(0x444444ff);
static const float focuscolor[]			= COLOR(0x61afefff);
static const float floatbordercolor[]	= COLOR(0x444444ff); 
static const float floatfocuscolor[]	= COLOR(0xc678ddff); 
static const float scratchfocuscolor[]	= COLOR(0x98c379ff); 
static const float urgentcolor[]		= COLOR(0xff0000ff);
static const float fullscreen_bg[]		= {0.0f, 0.0f, 0.0f, 1.0f}; 

static const char *cursor_theme	= "Mocu-White-Right";
static const char cursor_size[]	= "30"; 

static int enableautoswallow	= 1; 
static float swallowborder		= 1.0f; 

static const int corner_radius					= 8; 
static const int corner_radius_only_floating	= 0;

static const int shadow_sigma		= 20; 
static const float shadow_color[]	= COLOR(0x00000080);

static const struct blur_data blur_data	= { .num_passes = 2, .radius = 5, .noise = 0.02f,
											.brightness = 0.9f, .contrast = 0.9f, .saturation = 1.1f };
 


enum {
	VIEW_L = -1,
	VIEW_R = 1,
	SHIFT_L = -2,
	SHIFT_R = 2,
} RotateTags;

#define TAGCOUNT (9)

static int log_level = WLR_ERROR;

/* Autostart */
static const char *const autostart[] = {
	// "swaybg", "-i", "/usr/share/wallpapers/image24.png", "-m", "fill", NULL,
	"waybar", NULL,
	"dms", "run", NULL,
	NULL /* terminate */
};

static const Rule rules[] = {
	/* app_id		title	tags mask	isfloating	monitor	floatpos			scratchkey 	isterm	noswallow          */
	{ "foot",		NULL,	0,			0,			-1,		NULL,				0,			1,		0    }, 
	{ "nwg-look",	NULL,	0,			1,			-1,		"50% 50% -1h -1w ",	0,			0,		0    }, 
	{ "firefox",	NULL,	1 << 1,		0,			-1,		NULL,				0,			0,		0    }, 
	{ "spterm",		NULL,	0,			1,			-1,		"50% 50% 80% 80%",	't',		0,		0    }, 
};

/* layout(s) */
#define FORCE_VSPLIT 1 
static const Layout layouts[] = {
	/* symbol		arrange function */
	{ "\ue000",		tile },
	{ "\ue00E",		NULL }, 
	{ "\ue001",		monocle },
	{ "\ue003",		spiral },
	{ "\ue004",		dwindle },
	{ "\ue002",		deck },
	{ "\ue00C",		bstack },
	{ "\ue00D",		bstackhoriz },
	{ "\ue005",		grid },
	{ "\ue008",		nrowgrid },
	{ "\ue009",		horizgrid },
	{ "\ue00A",		gaplessgrid },
	{ "\ue006",		centeredmaster },
	{ "\ue007",		centeredfloatingmaster },
};

static const MonitorRule monrules[] = {
   /* name		mfact 	nmaster	scale	layout			rotate/reflect					x	y */
	{ NULL,		0.50f,	1,		2.0,	&layouts[0],	WL_OUTPUT_TRANSFORM_NORMAL,		-1,	-1 },
};

/* keyboard */
static const struct xkb_rule_names xkb_rules = {
	.layout = "gb",
};

static const int repeat_rate = 25;
static const int repeat_delay = 600;

/* Trackpad */
static const int tap_to_click									= 1;
static const int tap_and_drag									= 1;
static const int drag_lock										= 1;
static const int natural_scrolling								= 0;
static const int disable_while_typing							= 1;
static const int left_handed									= 0;
static const int middle_button_emulation						= 0;
static const enum libinput_config_scroll_method scroll_method	= LIBINPUT_CONFIG_SCROLL_2FG;
static const enum libinput_config_click_method click_method		= LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS;
static const uint32_t send_events_mode							= LIBINPUT_CONFIG_SEND_EVENTS_ENABLED;
static const enum libinput_config_accel_profile accel_profile	= LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE;
static const double accel_speed 								= 0.0;
static const enum libinput_config_tap_button_map button_map		= LIBINPUT_CONFIG_TAP_MAP_LRM;

#define MOD WLR_MODIFIER_LOGO
#define SFT WLR_MODIFIER_SHIFT
#define CTL WLR_MODIFIER_CTRL
#define ALT WLR_MODIFIER_ALT



#define TAGKEYS(KEY,TAG) \
	{ MOD,			KEY,	view,		{.ui = 1 << TAG} }, \
	{ MOD|CTL,		KEY,	toggleview,	{.ui = 1 << TAG} }, \
	{ MOD|SFT, 		KEY,	tag,		{.ui = 1 << TAG} }, \
	{ MOD|CTL|SFT,	KEY,	toggletag,	{.ui = 1 << TAG} }

#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static const char *termcmd[]		= { "foot", NULL };
static const char *menucmd[]		= { "menucmd", NULL };
static const char *webcmd[]			= { "firefox", NULL };
static const char *togglebarcmd[]	= { "pkill", "-SIGUSR1", "-x", "waybar", NULL };
static const char *spotify[]		= { "run-spotify.sh", NULL };

static const char *blup[]	= { "blup.sh", NULL };
static const char *bldown[]	= { "bldown.sh", NULL };


static const char *spotlight[]		= { "dms", "ipc", "call", "spotlight-bar", "toggle", NULL };
static const char *wpaper[]			= { "dms", "ipc", "call", "dash", "toggle", "wallpaper", NULL };
static const char *pmenu[]			= { "dms", "ipc", "call", "powermenu", "toggle", NULL };

static const char *sptermcmd[] 		= { "t", "foot", "-a", "spterm", NULL };

static const Key keys[] = {
	{ MOD,			XKB_KEY_space,		spawn,				{.v = menucmd} },
	{ MOD,			XKB_KEY_Return,		spawn,				{.v = termcmd} },
	{ MOD,			XKB_KEY_w,			spawn,				{.v = webcmd } },
	{ MOD,			XKB_KEY_p,			spawn,				{.v = spotlight } },
	{ MOD,			XKB_KEY_s,			spawn,				{.v = spotify } },
	{ MOD|SFT,		XKB_KEY_w,			spawn,				{.v = wpaper } },
	{ MOD|SFT,		XKB_KEY_x,			spawn,				{.v = pmenu } },

	{ 0,			XKB_KEY_XF86MonBrightnessUp,			spawn,				{.v = blup } },
	{ 0,			XKB_KEY_XF86MonBrightnessDown,			spawn,				{.v = bldown } },
	
	{ MOD,			XKB_KEY_grave,		togglescratch,		{.v = sptermcmd } },

	{ MOD,			XKB_KEY_j,			focusstack,			{.i = +1} },
	{ MOD,			XKB_KEY_k,			focusstack,			{.i = -1} },
	{ MOD,			XKB_KEY_i,			incnmaster,			{.i = +1} },
	{ MOD,			XKB_KEY_d,			incnmaster,			{.i = -1} },
	{ MOD,			XKB_KEY_h,			setmfact,			{.f = -0.05f} },
	{ MOD,			XKB_KEY_l,			setmfact,			{.f = +0.05f} },
    { MOD|SFT,		XKB_KEY_J,			rotate_clients,		{.i = +1} },
    { MOD|SFT,		XKB_KEY_K,			rotate_clients,		{.i = -1} },

	{ MOD, 			XKB_KEY_Up, 		incgaps, 			{.i = +1} },
	{ MOD,	 		XKB_KEY_Down, 		incgaps, 			{.i = -1} },
	{ MOD|SFT, 		XKB_KEY_g, 			togglegaps, 		{0} },
	{ MOD|CTL,		XKB_KEY_g, 			defaultgaps, 		{0} },

	{ MOD,			XKB_KEY_q,			killclient,			{0} },
	{ MOD|SFT, 		XKB_KEY_q,			quit,				{0} },

	{ MOD,			XKB_KEY_t,			setlayout,			{.v = &layouts[0]} },
	{ MOD,			XKB_KEY_f,			setlayout,			{.v = &layouts[1]} },
	{ MOD,			XKB_KEY_m,			setlayout,			{.v = &layouts[2]} },
	{ MOD,			XKB_KEY_b,			setlayout,			{.v = &layouts[6]} },
	{ MOD,			XKB_KEY_g,			setlayout,			{.v = &layouts[11]} },

	{ MOD,			XKB_KEY_Left,		rotatetags,			{.i = VIEW_L} },
	{ MOD,			XKB_KEY_Right,		rotatetags,			{.i = VIEW_R} },
	{ MOD|SFT, 		XKB_KEY_Left,		rotatetags,			{.i = SHIFT_L} },
	{ MOD|SFT, 		XKB_KEY_Right,		rotatetags,			{.i = SHIFT_R} },

	{ MOD|SFT,		XKB_KEY_b,			spawn,				{.v = togglebarcmd } },
	{ MOD|SFT, 		XKB_KEY_space,		togglefloating,		{0} },
	{ MOD|SFT,		XKB_KEY_f,			togglefullscreen,	{0} },
	{ MOD,			XKB_KEY_a,			toggleswallow,		{0} },
	{ MOD|SFT, 		XKB_KEY_A,			toggleautoswallow,	{0} },

	{ MOD,			XKB_KEY_0,			view,				{.ui = ~0} },
	{ MOD|SFT, 		XKB_KEY_0,			tag,				{.ui = ~0} },
	TAGKEYS(		XKB_KEY_1,								0),
	TAGKEYS(		XKB_KEY_2,								1),
	TAGKEYS(		XKB_KEY_3,								2),
	TAGKEYS(		XKB_KEY_4,								3),
	TAGKEYS(		XKB_KEY_5,								4),
	TAGKEYS(		XKB_KEY_6,								5),
	TAGKEYS(		XKB_KEY_7,								6),
	TAGKEYS(		XKB_KEY_8,								7),
	TAGKEYS(		XKB_KEY_9,								8),

#define CHVT(n) { CTL|ALT,XKB_KEY_F##n, chvt, {.ui = (n)} }
	CHVT(1), CHVT(2), CHVT(3), CHVT(4), CHVT(5), CHVT(6),
	CHVT(7), CHVT(8), CHVT(9), CHVT(10), CHVT(11), CHVT(12),
};

static const Button buttons[] = {
	{ MOD, BTN_LEFT,	moveresize,		{.ui = CurMove} },
	{ MOD, BTN_MIDDLE,	togglefloating, {0} },
	{ MOD, BTN_RIGHT,	moveresize,		{.ui = CurResize} },
};

static const Axis axes[] = {
	/* example of volume control:
	{ MOD, AxisUp,   spawn, SHCMD("volume-up_EXAMPLE") },
	{ MOD, AxisDown, spawn, SHCMD("volume-down_EXAMPLE") }, */
	{ 0, 0, NULL, {0} },
	/* does nothing, but the array cannot be empty */
};
