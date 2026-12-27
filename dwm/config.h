/* See LICENSE file for copyright and license details. */

/* Constants */
#define TERMINAL "st"
#define TERMCLASS "St"
#define BROWSER "firefox"

/* appearance */
static unsigned int borderpx 		= 2;        /* border pixel of windows */
static unsigned int snap      		= 32;       /* snap pixel */
static const int swallowfloating    	= 0;        /* 1 means swallow floating windows by default */
static const unsigned int gappih    	= 8;       /* horiz inner gap between windows */
static const unsigned int gappiv    	= 8;       /* vert inner gap between windows */
static const unsigned int gappoh    	= 8;       /* horiz outer gap between windows and screen edge */
static const unsigned int gappov    	= 8;       /* vert outer gap between windows and screen edge */
static int smartgaps          		= 0;        /* 1 means no outer gap when there is only one window */
static int showbar            		= 1;        /* 0 means no bar */
static int topbar             		= 1;        /* 0 means bottom bar */
static const char *fonts[]          	= { "Iosevka:size=10:antialias=true:autohint=true" };
static const char dmenufont[]       	= "Iosevka:size=10";
static const char normbgcolor[]       	= "#0d0d0d";
static const char normbordercolor[]    	= "#444444";
static const char normfgcolor[]       	= "#adadad";
static const char selfgcolor[]       	= "#0d0d0d";
static const char selbcolor[]        	= "#adadad";
static const char *colors[][3]      	= {
	/*               fg         	bg         		border   */
	[SchemeNorm] = { normfgcolor, 	normbgcolor, 	normbordercolor },
	[SchemeSel]  = { selfgcolor, 	selbcolor,  	selbcolor  },
};

/* tagging */
static const char *tags[] = { "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX" };
static const Rule rules[] = {
	/* class      instance    title           tags mask  isfloating  isterminal  noswallow  monitor */
	{ "Gimp",     NULL,       NULL,           0,         1,          0,          0,         -1 },
	{ TERMCLASS,  NULL,       NULL,           0,         0,          1,          0,         -1 },
	{ NULL,       NULL,       "Event Tester", 0,         0,          0,          1,         -1 },
        { TERMCLASS,  "bg",       NULL,           1 << 7,    0,          1,          0,         -1 },
};

/* layout(s) */
static float mfact = 0.55;           /* factor of master area size [0.05..0.95] */
static int nmaster = 1;              /* number of clients in master area */
static int resizehints = 0;          /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 60;  /* refresh rate (per second) for client move/resize */

#define FORCE_VSPLIT 1  /* nrowgrid layout: force two clients to always split vertically */
#include "vanitygaps.c"

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },    /* first entry is default */
	{ "[M]",      monocle },
	{ "[@]",      spiral },
	{ "[\\]",     dwindle },
	{ "D[]",      deck },
	{ "TTT",      bstack },
	{ "===",      bstackhoriz },
	{ "HHH",      grid },
	{ "###",      nrowgrid },
	{ "---",      horizgrid },
	{ ":::",      gaplessgrid },
	{ "|M|",      centeredmaster },
	{ ">M>",      centeredfloatingmaster },
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ NULL,       NULL },
};

/* key definitions */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },
#define STACKKEYS(MOD,ACTION) \
	{ MOD, XK_j,     ACTION##stack, {.i = INC(+1) } }, \
	{ MOD, XK_k,     ACTION##stack, {.i = INC(-1) } }, \
	/* { MOD, XK_grave, ACTION##stack, {.i = PREVSEL } }, \ */
	/* { MOD, XK_q,     ACTION##stack, {.i = 0 } }, \ */
	/* { MOD, XK_a,     ACTION##stack, {.i = 1 } }, \ */
	/* { MOD, XK_z,     ACTION##stack, {.i = 2 } }, \ */
	/* { MOD, XK_x,     ACTION##stack, {.i = -1 } }, */

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static char dmenumon[8];
static char *dmenucmd[] = { "dmenu_run", "-m", dmenumon, "-fn", "monospace:size=10", "-nb", "#222222", "-nf", "#bbbbbb", "-sb", "#005577", "-sf", "#eeeeee", NULL };
static const char *termcmd[]  = { TERMINAL, NULL };
static const char scratchpadname[] = "scratchpad";

#include <X11/XF86keysym.h>
#include "shift-tools.c"

static const Key keys[] = {
	/* modifier                     key        function        	argument */
	{ MODKEY,                       XK_p,      spawn,          	{.v = dmenucmd } },
	{ MODKEY,		        XK_Return, spawn,          	{.v = termcmd } },
	{ MODKEY,                       XK_b,      togglebar,      	{0} },
	STACKKEYS(MODKEY,                          			focus)
	STACKKEYS(MODKEY|ShiftMask,                			push)
	{ MODKEY,                       XK_k,      focusstack,     	{.i = -1 } },
	{ MODKEY,                       XK_i,      shiftviewclients,	{.i = +1 } },
	{ MODKEY|ShiftMask,             XK_i,      shiftview,         	{ .i = -1 } },
	{ MODKEY,   		    	XK_a,      togglegaps,     	{0} },
	{ MODKEY|ShiftMask,     	XK_a,      defaultgaps,     	{0} },
	{ MODKEY,                       XK_s,      spawn,	      	SHCMD("steam") },
	{ MODKEY,                       XK_d,      spawn,     		SHCMD("dmenu_run") },
	{ MODKEY,                       XK_h,      setmfact,       	{.f = -0.05} },
	{ MODKEY|ShiftMask,		XK_h,      shiftboth,      	{ .i = -1 }	},
	{ MODKEY|ControlMask,		XK_h,      shiftswaptags,  	{ .i = -1 }	},
	{ MODKEY|ControlMask,		XK_l,      shiftswaptags,  	{ .i = +1 }	},
	{ MODKEY|ShiftMask,             XK_l,      shiftboth,      	{ .i = +1 }	},
	{ MODKEY,                       XK_l,      setmfact,       	{.f = +0.05} },
	{ MODKEY|Mod4Mask,              XK_u,      incrgaps,       	{.i = +1 } },
	{ MODKEY|Mod4Mask|ShiftMask,    XK_u,      incrgaps,       	{.i = -1 } },
	{ MODKEY|Mod4Mask,              XK_i,      incrigaps,      	{.i = +1 } },
	{ MODKEY|Mod4Mask|ShiftMask,    XK_i,      incrigaps,      	{.i = -1 } },
	{ MODKEY,                       XK_o,      shiftviewclients,  	{ .i = +1 } },
	{ MODKEY|ShiftMask,             XK_o,      shiftview,         	{ .i = +1 } },
	{ MODKEY|Mod4Mask,              XK_6,      incrihgaps,     	{.i = +1 } },
	{ MODKEY|Mod4Mask|ShiftMask,    XK_6,      incrihgaps,     	{.i = -1 } },
	{ MODKEY|Mod4Mask,              XK_7,      incrivgaps,     	{.i = +1 } },
	{ MODKEY|Mod4Mask|ShiftMask,    XK_7,      incrivgaps,     	{.i = -1 } },
	{ MODKEY|Mod4Mask,              XK_8,      incrohgaps,     	{.i = +1 } },
	{ MODKEY|Mod4Mask|ShiftMask,    XK_8,      incrohgaps,     	{.i = -1 } },
	{ MODKEY|Mod4Mask,              XK_9,      incrovgaps,     	{.i = +1 } },
	{ MODKEY|Mod4Mask|ShiftMask,    XK_9,      incrovgaps,     	{.i = -1 } },
	{ MODKEY, 	  		XK_0,      view,    		{.ui = ~0} },
	{ MODKEY|ShiftMask,   		XK_0,      tag,    		{.ui = ~0} },
	{ MODKEY,                       XK_Tab,    view,           	{0} },
	{ MODKEY|ShiftMask,             XK_c,      killclient,     	{0} },
	{ MODKEY,                       XK_t,      setlayout,      	{.v = &layouts[0]} },
	{ MODKEY,                       XK_f,      togglefullscr,      	{0} },
	{ MODKEY,                       XK_m,      spawn,	      	SHCMD("~/.local/bin/music") },
	{ MODKEY,                       XK_r,      setlayout,      	{.v = &layouts[3]} },
	{ MODKEY|ShiftMask,             XK_r,      setlayout,      	{.v = &layouts[4]} },
	{ MODKEY,                       XK_space,  zoom,     		{0} },
	{ MODKEY|ShiftMask,             XK_space,  togglefloating, 	{0} },
	{ MODKEY,                       XK_0,      view,           	{.ui = ~0 } },
	{ MODKEY|ShiftMask,             XK_0,      tag,            	{.ui = ~0 } },
	{ MODKEY,                       XK_comma,  focusmon,       	{.i = -1 } },
	{ MODKEY,                       XK_period, focusmon,       	{.i = +1 } },
	{ MODKEY|ShiftMask,             XK_comma,  tagmon,         	{.i = -1 } },
	{ MODKEY|ShiftMask,             XK_period, tagmon,         	{.i = +1 } },
        { MODKEY,                       XK_q,           killclient,     {0} },
        { MODKEY|ShiftMask,             XK_q,           spawn,          SHCMD("qbittorrent") },
        { MODKEY,                       XK_w,           spawn,          {.v = (const char*[]){ BROWSER, NULL } } },
	TAGKEYS(                        XK_1,                      	0)
	TAGKEYS(                        XK_2,                      	1)
	TAGKEYS(                        XK_3,                      	2)
	TAGKEYS(                        XK_4,                      	3)
	TAGKEYS(                        XK_5,                      	4)
	TAGKEYS(                        XK_6,                      	5)
	TAGKEYS(                        XK_7,                      	6)
	TAGKEYS(                        XK_8,                      	7)
	TAGKEYS(                        XK_9,                      	8)
       	{ MODKEY|ShiftMask,          	XK_BackSpace, quit,        	{0} },
	{ MODKEY,                       XK_F5,     xresreload,     	{0} },
        { MODKEY,                       XK_F9,          spawn,          SHCMD("setxkbmap latam") },
        { MODKEY,                       XK_F10,         spawn,          SHCMD("setxkbmap ru") },
        { MODKEY,                       XK_F11,         spawn,          SHCMD("mpv --untimed --no-cache --no-osc --no-input-default-bindings --profile=low-latency --input-conf=/dev/null --title=webcam $(ls /dev/video[0,2,4,6,8] | tail -n 1)") },
	{ MODKEY,			XK_F12,		spawn,		SHCMD("scrot") },
	{ 0, XF86XK_AudioMute,          spawn,          SHCMD("pamixer -t") },
        { 0, XF86XK_AudioRaiseVolume,   spawn,          SHCMD("pamixer --allow-boost -i 3") },
        { 0, XF86XK_AudioLowerVolume,   spawn,          SHCMD("pamixer --allow-boost -d 3") },
        { 0, XF86XK_AudioMicMute,       spawn,          SHCMD("pactl set-source-mute @DEFAULT_SOURCE@ toggle") },
        { 0, XF86XK_AudioPrev,          spawn,          SHCMD("cmus-remote -r") },
        { 0, XF86XK_AudioNext,          spawn,          SHCMD("cmus-remote -n") },
        { 0, XF86XK_AudioPause,         spawn,          SHCMD("cmus-remote -u") },
        { 0, XF86XK_AudioPlay,          spawn,          SHCMD("cmus-remote -u") },
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button1,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};
/* X resources to update */
static const XResPref resources[] = {
       /* name                type     address */
       { "dwm.font",          STRING,  &fonts[0] },
       { "dwm.dmenufont",     STRING,  &dmenucmd[4] },
       { "dwm.background",    STRING,  &dmenucmd[6] },
       { "dwm.foreground",    STRING,  &dmenucmd[8] },
       { "dwm.backgroundSel", STRING,  &dmenucmd[10] },
       { "dwm.foregroundSel", STRING,  &dmenucmd[12] },
       { "dwm.foreground",    STRING,  &colors[SchemeNorm][ColFg] },
       { "dwm.background",    STRING,  &colors[SchemeNorm][ColBg] },
       { "dwm.border",        STRING,  &colors[SchemeNorm][ColBorder] },
       { "dwm.foregroundSel", STRING,  &colors[SchemeSel][ColFg] },
       { "dwm.backgroundSel", STRING,  &colors[SchemeSel][ColBg] },
       { "dwm.borderSel",     STRING,  &colors[SchemeSel][ColBorder] },
       { "dwm.borderpx",      INTEGER, &borderpx },
       { "dwm.snap",          INTEGER, &snap },
       { "dwm.showbar",       INTEGER, &showbar },
       { "dwm.topbar",        INTEGER, &topbar },
       { "dwm.nmaster",       INTEGER, &nmaster },
       { "dwm.resizehints",   INTEGER, &resizehints },
       { "dwm.mfact",         FLOAT,   &mfact },
};
