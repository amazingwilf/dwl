/*
 * Vanitygaps and additional layouts for dwl.
 * Based on the dwl vanitygaps patch by Bonicgamer and
 * Leonardo Hernández Hernández, and Bakkeby's dwm vanitygaps patch.
 * See LICENSE and LICENSE.dwm for copyright and license details.
 *
 * dwl's resize() takes a border-INCLUSIVE wlr_box. Never subtract the
 * border widths from the calculated cells, and never use a resized client's
 * geometry to calculate the next cell (size hints can change that geometry).
 */

static int enablegaps = 1;

static void
setgaps(int oh, int ov, int ih, int iv)
{
	if (!selmon)
		return;
	selmon->gappoh = MAX(oh, 0);
	selmon->gappov = MAX(ov, 0);
	selmon->gappih = MAX(ih, 0);
	selmon->gappiv = MAX(iv, 0);
	arrange(selmon);
}

static int
addgap(int gap, int delta)
{
	/* Handle even unusually large user-defined keybinding increments. */
	long long value = (long long)gap + delta;
	return (int)MAX(0LL, MIN((long long)INT_MAX, value));
}

void
defaultgaps(const Arg *arg)
{
	setgaps(gappoh, gappov, gappih, gappiv);
}

void
incgaps(const Arg *arg)
{
	if (!selmon || !arg)
		return;
	setgaps(addgap(selmon->gappoh, arg->i), addgap(selmon->gappov, arg->i),
			addgap(selmon->gappih, arg->i), addgap(selmon->gappiv, arg->i));
}

void
incigaps(const Arg *arg)
{
	if (!selmon || !arg)
		return;
	setgaps(selmon->gappoh, selmon->gappov,
			addgap(selmon->gappih, arg->i), addgap(selmon->gappiv, arg->i));
}

void
incihgaps(const Arg *arg)
{
	if (!selmon || !arg)
		return;
	setgaps(selmon->gappoh, selmon->gappov,
			addgap(selmon->gappih, arg->i), selmon->gappiv);
}

void
incivgaps(const Arg *arg)
{
	if (!selmon || !arg)
		return;
	setgaps(selmon->gappoh, selmon->gappov,
			selmon->gappih, addgap(selmon->gappiv, arg->i));
}

void
incogaps(const Arg *arg)
{
	if (!selmon || !arg)
		return;
	setgaps(addgap(selmon->gappoh, arg->i), addgap(selmon->gappov, arg->i),
			selmon->gappih, selmon->gappiv);
}

void
incohgaps(const Arg *arg)
{
	if (!selmon || !arg)
		return;
	setgaps(addgap(selmon->gappoh, arg->i), selmon->gappov,
			selmon->gappih, selmon->gappiv);
}

void
incovgaps(const Arg *arg)
{
	if (!selmon || !arg)
		return;
	setgaps(selmon->gappoh, addgap(selmon->gappov, arg->i),
			selmon->gappih, selmon->gappiv);
}

void
togglegaps(const Arg *arg)
{
	Monitor *m;
	enablegaps = !enablegaps;
	/* The original toggle is global; update every output immediately. */
	wl_list_for_each(m, &mons, link)
		arrange(m);
}

typedef struct {
	struct wlr_box area;
	int n, ih, iv, minsize;
} GapLayout;

static int
istiled(Client *c, Monitor *m)
{
	return VISIBLEON(c, m) && !c->isfloating && !c->isfullscreen;
}

static GapLayout
getgaps(Monitor *m)
{
	GapLayout g = {.area = m->w, .minsize = 1};
	Client *c;
	int oh, ov;

	wl_list_for_each(c, &clients, link) {
		if (istiled(c, m)) {
			g.n++;
			g.minsize = MAX(g.minsize, 1 + 2 * (int)c->bw);
		}
	}
	if (!enablegaps)
		return g;
	g.ih = MAX(m->gappih, 0);
	g.iv = MAX(m->gappiv, 0);
	if (smartgaps && g.n == 1)
		return g;

	/* Keep signed geometry and clamp extreme gaps to the usable area. */
	oh = MIN(MAX(m->gappoh, 0), MAX(0, (g.area.height - g.minsize) / 2));
	ov = MIN(MAX(m->gappov, 0), MAX(0, (g.area.width - g.minsize) / 2));
	g.area.x += ov;
	g.area.y += oh;
	g.area.width -= 2 * ov;
	g.area.height -= 2 * oh;
	return g;
}

static int
fitgap(int extent, int n, int gap, int minsize)
{
	if (n < 2 || extent / n < minsize)
		return 0;
	return MIN(gap, (extent - n * minsize) / (n - 1));
}

/* One cell in an even partition, distributing spare pixels to early cells.
 * horizontal = 1: side by side; horizontal = 0: top to bottom.
 * If even zero gaps cannot fit the cells, overlap them instead of running
 * off the output or requesting negative dimensions. */
static struct wlr_box
gapcell(struct wlr_box area, int horizontal, int n, int i, int gap, int minsize)
{
	int extent = horizontal ? area.width : area.height;
	int size, rest, offset;

	if (n <= 1 || extent / n < minsize)
		return area;
	gap = fitgap(extent, n, gap, minsize);
	extent -= gap * (n - 1);
	size = extent / n;
	rest = extent % n;
	offset = i * (size + gap) + MIN(i, rest);
	size += i < rest;
	if (horizontal) {
		area.x += offset;
		area.width = size;
	} else {
		area.y += offset;
		area.height = size;
	}
	return area;
}

/* Split a box at mfact, or at one half, leaving the second box as the
 * exact remainder. Returns false if two border-inclusive cells cannot fit. */
static int
gapsplit(struct wlr_box area, int horizontal, float factor, int gap,
		int minsize, struct wlr_box *first, struct wlr_box *second)
{
	int extent = horizontal ? area.width : area.height;
	int size, remaining;

	*first = *second = area;
	if (extent / 2 < minsize)
		return 0;
	gap = fitgap(extent, 2, gap, minsize);
	remaining = extent - gap;
	size = (int)round((double)remaining * factor);
	size = MAX(minsize, MIN(size, remaining - minsize));
	if (horizontal) {
		first->width = size;
		second->x += size + gap;
		second->width = remaining - size;
	} else {
		first->height = size;
		second->y += size + gap;
		second->height = remaining - size;
	}
	return 1;
}

static void
tiledeck(Monitor *m, int isdeck)
{
	GapLayout g = getgaps(m);
	struct wlr_box master = g.area, stack = g.area;
	int i = 0, nm = MIN(g.n, MAX(0, m->nmaster)), ns = g.n - nm;
	Client *c;

	if (!g.n)
		return;
	if (nm && ns)
		gapsplit(g.area, 1, m->mfact, g.iv, g.minsize, &master, &stack);

	wl_list_for_each(c, &clients, link) {
		if (!istiled(c, m))
			continue;
		if (i < nm)
			resize(c, gapcell(master, 0, nm, i, g.ih, g.minsize), 0);
		else if (isdeck)
			resize(c, stack, 0);
		else
			resize(c, gapcell(stack, 0, ns, i - nm, g.ih, g.minsize), 0);
		i++;
	}
	if (isdeck && ns) {
		snprintf(m->ltsymbol, LENGTH(m->ltsymbol), "D %d", ns);
		if ((c = focustop(m)))
			wlr_scene_node_raise_to_top(&c->scene->node);
	}
}

void
tile(Monitor *m)
{
	tiledeck(m, 0);
}

void
deck(Monitor *m)
{
	tiledeck(m, 1);
}

void
monocle(Monitor *m)
{
	GapLayout g = getgaps(m);
	Client *c;

	wl_list_for_each(c, &clients, link) {
		if (istiled(c, m))
			resize(c, monoclegaps ? g.area : m->w, 0);
	}
	// if (g.n)
	// 	snprintf(m->ltsymbol, LENGTH(m->ltsymbol), "[%d]", g.n);
	if ((c = focustop(m)))
		wlr_scene_node_raise_to_top(&c->scene->node);
}

/* Bottomstack: master clients across the top, and stack clients
 * across the bottom (bstack) or top-to-bottom (bstackhoriz). */
static void
bottomstack(Monitor *m, int horizontal)
{
	GapLayout g = getgaps(m);
	struct wlr_box master = g.area, stack = g.area;
	int i = 0, nm = MIN(g.n, MAX(0, m->nmaster)), ns = g.n - nm;
	Client *c;

	if (!g.n)
		return;
	if (nm && ns)
		gapsplit(g.area, 0, m->mfact, g.ih, g.minsize, &master, &stack);

	wl_list_for_each(c, &clients, link) {
		if (!istiled(c, m))
			continue;
		if (i < nm)
			resize(c, gapcell(master, 1, nm, i, g.iv, g.minsize), 0);
		else
			resize(c, gapcell(stack, horizontal, ns, i - nm,
					horizontal ? g.iv : g.ih, g.minsize), 0);
		i++;
	}
}

void
bstack(Monitor *m)
{
	bottomstack(m, 1);
}

void
bstackhoriz(Monitor *m)
{
	bottomstack(m, 0);
}

/* Centered master: stack clients alternate right, left, right, left.
 * With a single stack client the layout is the same as tile. */
void
centeredmaster(Monitor *m)
{
	GapLayout g = getgaps(m);
	struct wlr_box master = g.area, left = g.area, right = g.area;
	int i = 0, nm = MIN(g.n, MAX(0, m->nmaster)), ns = g.n - nm;
	int gap, available, remaining;
	Client *c;

	if (!g.n)
		return;
	if (!nm || ns <= 1) {
		tile(m);
		return;
	}

	if (g.area.width / 3 >= g.minsize) {
		gap = fitgap(g.area.width, 3, g.iv, g.minsize);
		available = g.area.width - 2 * gap;
		master.width = (int)round((double)available * m->mfact);
		master.width = MAX(g.minsize, MIN(master.width, available - 2 * g.minsize));
		remaining = available - master.width;
		left.width = remaining / 2;
		right.width = remaining - left.width;
		master.x += left.width + gap;
		right.x = master.x + master.width + gap;
	}
	wl_list_for_each(c, &clients, link) {
		if (!istiled(c, m))
			continue;
		if (i < nm)
			resize(c, gapcell(master, 0, nm, i, g.ih, g.minsize), 0);
		else if ((i - nm) % 2)
			resize(c, gapcell(left, 0, ns / 2, (i - nm) / 2, g.ih, g.minsize), 0);
		else
			resize(c, gapcell(right, 0, (ns + 1) / 2, (i - nm) / 2, g.ih, g.minsize), 0);
		i++;
	}
}

/* Centered floating master: master row overlays a full-width stack row.
 * Both sets remain tiled clients, retaining normal focus/zoom behaviour. */
void
centeredfloatingmaster(Monitor *m)
{
	GapLayout g = getgaps(m);
	struct wlr_box master = g.area;
	int i = 0, nm = MIN(g.n, MAX(0, m->nmaster)), ns = g.n - nm;
	int gap = g.iv;
	Client *c;

	if (!g.n)
		return;
	if (nm && ns) {
		master.width = (int)round((double)g.area.width *
				(g.area.width > g.area.height ? m->mfact : 0.9));
		master.height = (int)round((double)g.area.height *
				(g.area.width > g.area.height ? 0.9 : m->mfact));
		master.width = MAX(MIN(g.area.width, g.minsize), MIN(master.width, g.area.width));
		master.height = MAX(MIN(g.area.height, g.minsize), MIN(master.height, g.area.height));
		master.x += (g.area.width - master.width) / 2;
		master.y += (g.area.height - master.height) / 2;
		gap = (int)(g.iv * 0.8);
	}
	wl_list_for_each(c, &clients, link) {
		if (!istiled(c, m))
			continue;
		if (i < nm) {
			resize(c, gapcell(master, 1, nm, i, gap, g.minsize), 0);
			if (ns)
				wlr_scene_node_raise_to_top(&c->scene->node);
		} else {
			resize(c, gapcell(g.area, 1, ns, i - nm, g.iv, g.minsize), 0);
		}
		i++;
	}
	if ((c = focustop(m)))
		wlr_scene_node_raise_to_top(&c->scene->node);
}

/* Fibonacci: first split uses mfact; subsequent cuts halve the remaining
 * rectangle. Spiral rotates left/top/right/bottom; dwindle uses left/top.
 * Once the rectangle is too small, remaining clients share it (like deck). */
static void
fibonacci(Monitor *m, int isdwindle)
{
	GapLayout g = getgaps(m);
	struct wlr_box remaining = g.area, first, second, cell;
	int i = 0, direction, horizontal, stopped = 0;
	Client *c;

	wl_list_for_each(c, &clients, link) {
		if (!istiled(c, m))
			continue;
		direction = i % (isdwindle ? 2 : 4);
		horizontal = !(direction % 2);
		cell = remaining;
		if (!stopped && i < g.n - 1) {
			if (!gapsplit(remaining, horizontal, i ? 0.5f : m->mfact,
					horizontal ? g.iv : g.ih, g.minsize, &first, &second)) {
				stopped = 1;
			} else if (direction < 2) {
				cell = first;
				remaining = second;
			} else {
				cell = second;
				remaining = first;
			}
		}
		resize(c, cell, 0);
		i++;
	}
}

void
spiral(Monitor *m)
{
	fibonacci(m, 0);
}

void
dwindle(Monitor *m)
{
	fibonacci(m, 1);
}

static int
gridrows(int n)
{
	int rows = 1;
	while (rows < (n - 1) / rows + 1)
		rows++;
	return rows;
}

/* Regular grid, filled column first. The final column can have empty cells. */
void
grid(Monitor *m)
{
	GapLayout g = getgaps(m);
	int rows, cols, i = 0;
	struct wlr_box column;
	Client *c;

	if (!g.n)
		return;
	rows = gridrows(g.n);
	cols = (g.n - 1) / rows + 1;
	wl_list_for_each(c, &clients, link) {
		if (!istiled(c, m))
			continue;
		column = gapcell(g.area, 1, cols, i / rows, g.iv, g.minsize);
		resize(c, gapcell(column, 0, rows, i % rows, g.ih, g.minsize), 0);
		i++;
	}
}

/* Gapless grid fills every column completely. Longer columns go last;
 * five clients use two columns (2 + 3), following Bakkeby's layout. */
void
gaplessgrid(Monitor *m)
{
	GapLayout g = getgaps(m);
	int cols, rows, col = 0, row = 0;
	struct wlr_box column;
	Client *c;

	if (!g.n)
		return;
	cols = g.n == 5 ? 2 : gridrows(g.n);
	wl_list_for_each(c, &clients, link) {
		if (!istiled(c, m))
			continue;
		rows = g.n / cols + (col >= cols - g.n % cols);
		column = gapcell(g.area, 1, cols, col, g.iv, g.minsize);
		resize(c, gapcell(column, 0, rows, row, g.ih, g.minsize), 0);
		if (++row == rows) {
			row = 0;
			col++;
		}
	}
}

/* Horizontal grid: one row for <=2 clients; otherwise two full rows. */
void
horizgrid(Monitor *m)
{
	GapLayout g = getgaps(m);
	struct wlr_box top = g.area, bottom = g.area;
	int i = 0, ntop = g.n <= 2 ? g.n : g.n / 2;
	Client *c;

	if (!g.n)
		return;
	if (g.n > ntop)
		gapsplit(g.area, 0, 0.5f, g.ih, g.minsize, &top, &bottom);
	wl_list_for_each(c, &clients, link) {
		if (!istiled(c, m))
			continue;
		if (i < ntop)
			resize(c, gapcell(top, 1, ntop, i, g.iv, g.minsize), 0);
		else
			resize(c, gapcell(bottom, 1, g.n - ntop, i - ntop, g.iv, g.minsize), 0);
		i++;
	}
}

/* nrowgrid: nmaster + 1 rows, with the remaining clients distributed
 * among the later rows, as in the original vanitygaps implementation. */
void
nrowgrid(Monitor *m)
{
	GapLayout g = getgaps(m);
	int rows, cols, row = 0, col = 0, used = 0;
	struct wlr_box area;
	Client *c;

	if (!g.n)
		return;
	rows = MIN(MAX(m->nmaster, 0), g.n - 1) + 1;
	if (FORCE_VSPLIT && g.n == 2)
		rows = 1;
	cols = g.n / rows;
	wl_list_for_each(c, &clients, link) {
		if (!istiled(c, m))
			continue;
		area = gapcell(g.area, 0, rows, row, g.ih, g.minsize);
		resize(c, gapcell(area, 1, cols, col, g.iv, g.minsize), 0);
		used++;
		if (++col == cols && used < g.n) {
			col = 0;
			row++;
			cols = (g.n - used) / (rows - row);
		}
	}
}
