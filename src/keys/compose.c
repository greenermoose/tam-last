/* Dead-key and Compose sequences, matched by libtam-keymap.
 *
 * The rules live in libtam (tam_compose(3)). This file only translates our
 * layout symbols, a Unicode codepoint or TL_KEY_DEAD_BIT | id, to keysyms. */
#include "tam-last/keys.h"

static tam_keysym_t keysym(uint32_t sym)
{
	static const tam_keysym_t dead[TL_DEAD_COUNT] = {
		[0] = TAM_KEYSYM_Multi_key, /* TL_COMPOSE_START */
		[TL_DEAD_ACUTE] = TAM_KEYSYM_dead_acute,
		[TL_DEAD_GRAVE] = TAM_KEYSYM_dead_grave,
		[TL_DEAD_CIRCUMFLEX] = TAM_KEYSYM_dead_circumflex,
		[TL_DEAD_TILDE] = TAM_KEYSYM_dead_tilde,
		[TL_DEAD_DIAERESIS] = TAM_KEYSYM_dead_diaeresis,
		[TL_DEAD_CEDILLA] = TAM_KEYSYM_dead_cedilla,
		[TL_DEAD_RING] = TAM_KEYSYM_dead_abovering,
	};
	if (sym == 0)
		return TAM_KEYSYM_NO_SYMBOL;
	if ((sym & TL_KEY_DEAD_BIT) != 0) {
		uint32_t id = sym & ~TL_KEY_DEAD_BIT;
		return id < TL_DEAD_COUNT ? dead[id] : TAM_KEYSYM_NO_SYMBOL;
	}
	return 0x01000000u | sym; /* the keysym form of any codepoint */
}

void tl_compose_init(struct tl_compose *c)
{
	tam_compose_init(&c->state);
}

void tl_compose_reset(struct tl_compose *c)
{
	tam_compose_reset(&c->state);
}

bool tl_compose_active(const struct tl_compose *c)
{
	return tam_compose_active(&c->state);
}

enum tl_compose_status tl_compose_feed(struct tl_compose *c, uint32_t sym,
	uint32_t *out_cp)
{
	switch (tam_compose_feed(&c->state, keysym(sym), out_cp)) {
	case TAM_COMPOSE_PENDING: return TL_COMPOSE_PENDING;
	case TAM_COMPOSE_COMPLETED: return TL_COMPOSE_DONE;
	case TAM_COMPOSE_CANCELLED: return TL_COMPOSE_CANCELLED;
	case TAM_COMPOSE_IDLE: break;
	}
	return TL_COMPOSE_IDLE;
}
