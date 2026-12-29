# `push_swap` Code Review — Remaining Issues & Fixes

This review covers all remaining issues (plus a few regressions introduced by the recent refactor) across the codebase, along with concrete fixes for each.

---

## 1. Critical Bugs & Regressions

### 1.1 `checker_bonus.c` — Broken error path, memory leak, and missing `OK`/`KO` on empty stdin
**File:** [checker_bonus.c](file:///home/dragon/DragonLab/Github/push_swap/checker_bonus.c#L72-L117)

1. **Missing return on parse/allocation failure (lines 103–105):** If `ft_parse_bonus` or `ft_to_stack` fails, it prints `Error\n` and falls through into `ft_checker(...)`, which may print a second `Error\n`, `OK\n`, or `KO\n`.
2. **Memory leak on empty stdin (lines 106–107):** `if (check == -1) return (0);` skips `ft_lstclear(&c.a)`, `ft_lstclear(&c.b)`, and `free(c.numbers)`.
3. **Wrong output on empty stdin (lines 73–74, 106–107):** When stdin is empty (0 operations), `checker` exits silently instead of printing `OK\n` (if already sorted) or `KO\n` (if unsorted).

**Fix:**
In `ft_checker`, handle empty stdin as a valid 0-op run instead of returning `-1`:
```c
static int	ft_checker(t_stack *a, t_stack *b, char *joined, int is_executed)
{
	char	*ret;
	char	*temp;
	char	**splited;
	char	**iter;

	ret = get_next_line(0);
	if (!ret)
		return (1);
	while (ret && ret[0] != '\n' && ft_strchr(ret, '\n'))
	{
		temp = ft_strjoin(joined, ret);
		free(joined);
		free(ret);
		if (!temp)
			return (0);
		joined = temp;
		ret = get_next_line(0);
	}
	splited = ft_split(joined, '\n');
	free(joined);
	free(ret);
	iter = splited;
	while (!ret && iter && *iter && is_executed)
		is_executed = exec_op(*(iter++), a, b);
	free_db((void **)splited);
	return (!ret && is_executed && splited);
}
```
In `main`, clean up and return early on parse failure:
```c
	if (!ft_parse_bonus(argc, argv, &c) || !ft_to_stack(&c))
		write(2, "Error\n", 6);
	else if (!ft_checker(&c.a, &c.b, NULL, 1))
		write(2, "Error\n", 6);
	else if (is_sorted(&c.a, &c.b))
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	ft_lstclear(&c.a);
	ft_lstclear(&c.b);
	free(c.numbers);
	return (0);
```

---

### 1.2 `ss`, `rr`, `rrr` print wrong ops and can underflow `size_t` counters
**Files:** [swap_op.c](file:///home/dragon/DragonLab/Github/push_swap/swap_op.c#L31-L39), [rotate_op.c](file:///home/dragon/DragonLab/Github/push_swap/rotate_op.c#L31-L39), [rrotate_op.c](file:///home/dragon/DragonLab/Github/push_swap/rrotate_op.c#L31-L39)

1. Calling `sa`/`sb` (etc.) still prints `"sa\nsb\n"` instead of `"ss\n"` (same for `rr`/`rrr`).
2. If either stack has fewer than 2 elements, `sa`/`sb` returns early without incrementing `ops->sa`/`ops->sb`/`ops->total`, so the subsequent `ops->sa--` / `ops->sb--` / `ops->total--` **underflows `size_t` to `SIZE_MAX`**.
3. If `ops == NULL`, `ops->ss++` segfaults.

**Fix:** Call the underlying helpers in `ops.c` with `NULL` for `ops` and only count/print once:
```c
void	ss(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
	int	did_a;
	int	did_b;

	did_a = swap(stack_a, NULL);
	did_b = swap(stack_b, NULL);
	if (!did_a && !did_b)
		return ;
	if (ops)
	{
		ops->ss++;
		ops->total++;
	}
	write(1, "ss\n", 3);
}
```
Apply the same pattern to `rr` (using `rotate` and `"rr\n"`) and `rrr` (using `rrotate` and `"rrr\n"`).

---

### 1.3 `ops.c` — `rrotate` runs on 1-element stacks; `swap` ignores `rank`
**File:** [ops.c](file:///home/dragon/DragonLab/Github/push_swap/ops.c#L3-L25)

1. `rrotate` checks `if (!stack || !stack->top)` instead of `if (!stack || stack->size < 2)`. On a 1-element stack it returns `1`, increments `ops`, and prints `rra`/`rrb` even though it is a no-op.
2. `swap` swaps `val` only, leaving `rank` out of sync with `val` if called before rank-based sorting.

**Fix:**
```c
int	rrotate(t_stack *stack, t_ops *ops)
{
	if (!stack || stack->size < 2)
		return (0);
	stack->top = stack->top->prev;
	if (ops)
		ops->total++;
	return (1);
}
```
In `swap`, also swap `rank`:
```c
	size_t	tmp_rank;

	tmp_rank = stack->top->rank;
	stack->top->rank = stack->top->next->rank;
	stack->top->next->rank = tmp_rank;
```

---

### 1.4 `ft_convert2.c` — `ret +=` breaks error check and byte count; negative float & rounding bugs
**File:** [ft_convert2.c](file:///home/dragon/DragonLab/Github/push_swap/ft_convert2.c#L31-L54)

1. Line 33 uses `ret += ft_dllputnbr(...)` instead of `ret = ft_dllputnbr(...)`. A `-1` return from `ft_dllputnbr` turns `1` into `0`, bypassing `if (ret == -1)` and inflating `total`.
2. Negative floats print a minus sign on each fractional digit (e.g. `-1.25` prints `-1.-2-5`), and values in `(-1, 0)` drop the `-`.
3. Truncation instead of rounding (e.g. `0.29 * 100 = 28.999999999999996` prints `.28`).
4. `ft_ullpower(10, prec)` overflows `size_t` if `prec > 19`.

**Fix:** Change `ret +=` to `ret =`. For negative values, print `'-'` and negate `r` before computing `int_part` and `mantissa`, and add `0.5` before casting `mantissa`:
```c
	if (r < 0)
	{
		if (ft_dputchar(fd, '-') == -1)
			return (-1);
		r = -r;
		/* add 1 to final returned byte count */
	}
	int_part = (long long)r;
	mantissa = (long long)((r - int_part) * (double)pow + 0.5);
	if ((size_t)mantissa >= pow)
	{
		int_part++;
		mantissa -= pow;
	}
```

---

### 1.5 Uninitialized `c->algo` read in `make_bench` (UB)
**Files:** [parser_utils2.c](file:///home/dragon/DragonLab/Github/push_swap/parser_utils2.c#L15-L27), [main.c](file:///home/dragon/DragonLab/Github/push_swap/main.c#L26-L27), [bench.c](file:///home/dragon/DragonLab/Github/push_swap/bench.c#L30-L35)

When running `./push_swap 2 1 3 --bench` (`ADAPTIVE` with `size <= 3`), `sort_small_stack` is called directly without setting `c->algo`. `ft_init_container` never initializes `c->algo`, so `make_bench` reads uninitialized stack garbage.

**Fix:** Initialize `c->algo = SIMPLE_ALGO;` in `ft_init_container`, and explicitly set `c->algo = SIMPLE_ALGO;` in `main.c` before calling `sort_small_stack` (or handle a `NONE` enum value cleanly).

---

### 1.6 `ft_dprintf` & `bench.c` — `va_arg` type mismatches, write-only fd failure, and masked pointer error
**Files:** [ft_dprintf.c](file:///home/dragon/DragonLab/Github/push_swap/ft_dprintf.c#L41-L44), [ft_dprintf.c](file:///home/dragon/DragonLab/Github/push_swap/ft_dprintf.c#L76-L77), [bench.c](file:///home/dragon/DragonLab/Github/push_swap/bench.c#L46-L50), [ft_convert.c](file:///home/dragon/DragonLab/Github/push_swap/ft_convert.c#L34)

1. `ft_dprintf.c` lines 42 & 44 pop `va_arg(*ap, unsigned long)` for `%x`/`%X`, then pass it to `ft_duiputnbr_base(fd, unsigned int, ...)`. Change both to `va_arg(*ap, unsigned int)`.
2. `bench.c` lines 46–50 pass `size_t` fields of `t_ops` to `%d` (which reads `int`). Cast them to `(int)` or add a `%zu`/size_t specifier (or use `unsigned int`).
3. `ft_dprintf.c` line 77 uses `read(fd, NULL, 0) == -1`, which fails when `fd` (e.g. redirected `stderr`) is write-only. Use `if (!format || fd < 0)` (or `write(fd, NULL, 0) == -1`).
4. `ft_convert.c` line 34 returns `ft_dulputnbr_base(fd, n, LHEX_BASE) + 2`, turning a `-1` error into `1`. Store the result in `int ret`, check `if (ret == -1) return (-1);`, then `return (ret + 2);`.

---

## 2. Other Safety & Edge-Case Bugs

| Location | Problem | Fix |
| --- | --- | --- |
| [complex.c](file:///home/dragon/DragonLab/Github/push_swap/complex.c#L35-L45) | `c->a.size - 1` underflows `size_t` + NULL derefs if called with `size == 0`. | Add `if (!c || !c->a.top || c->a.size < 2) return ;` at the start of `complex_sort`. |
| [ft_string3.c](file:///home/dragon/DragonLab/Github/push_swap/ft_string3.c#L51) | `while (s[i] == c && s[i])` reads past `'\0'` if `c == '\0'`. | Swap operands to `while (s[i] && s[i] == c)`. |
| [ft_string3.c](file:///home/dragon/DragonLab/Github/push_swap/ft_string3.c#L31) | `set_part` returns `holder` instead of advancing past the final token. | Return `holder + ft_strlen(holder)` instead of `holder`. |
| [ft_string2.c](file:///home/dragon/DragonLab/Github/push_swap/ft_string2.c#L19-L22) | `if (s1 && s2 && s1 == s2)` still dereferences `NULL` below. | Either remove the misleading `s1 && s2 &&` or handle `NULL` explicitly. |
| [main.c](file:///home/dragon/DragonLab/Github/push_swap/main.c#L73-L74) | `if (argc <= 1) return (-1);` exits with `255` instead of `0`. | Change to `return (0);`. |
| [parser.c](file:///home/dragon/DragonLab/Github/push_swap/parser.c#L15-L33) | Accepts flags inside quoted strings (`"1 --simple 2"`) and silently overwrites duplicate/conflicting flags (`--simple --complex`). | Track whether a strategy flag / bench flag was already seen and return `0` on duplicates; optionally parse flags before calling `split_args`. |
| [parser_utils.c](file:///home/dragon/DragonLab/Github/push_swap/parser_utils.c#L20-L64) | `-(long)INT_MIN` is UB on 32-bit `long`; accepts `\t`–`\r` inside integer tokens; re-parses with `ft_atoi(str)`. | Use `unsigned long limit = (unsigned long)INT_MAX + (sign < 0);` and assign `*value = (int)(res * sign);` directly (handling `INT_MIN` safely via `-(int)(res - 1) - 1` or `long long`). |
| [get_next_line.c](file:///home/dragon/DragonLab/Github/push_swap/get_next_line.c#L66-L99) | Static `stash` leaks if `checker` stops reading early (blank line followed by more input) or if `buff` / `line` `malloc` fails. | Free `*stash` and set `*stash = NULL` on `buff` / `line` `malloc` failure; drain or reset `stash` when `checker` exits early (e.g., call `get_next_line` with a negative fd or add a cleanup path). |
| `ops` wrappers ([push_op.c](file:///home/dragon/DragonLab/Github/push_swap/push_op.c), [swap_op.c](file:///home/dragon/DragonLab/Github/push_swap/swap_op.c), [rotate_op.c](file:///home/dragon/DragonLab/Github/push_swap/rotate_op.c), [rrotate_op.c](file:///home/dragon/DragonLab/Github/push_swap/rrotate_op.c)) | Dereference `ops->...` without checking `if (ops)` (unlike `ops.c`). | Guard with `if (ops)` or ensure `ops` is never passed as `NULL`. |

---

## 3. Makefile Issues (Unnecessary Relinking & Stale Builds)

**File:** [Makefile](file:///home/dragon/DragonLab/Github/push_swap/Makefile#L9-L41)

1. **Headers attached to link targets instead of `.o` files (lines 21–27):**
   - Modifying any header in `HEADERS`/`HEADERS_BONUS` **does not recompile any `.o` files**. It unnecessarily relinks stale `.o` files into an out-of-sync binary.
   - **Fix:** Remove `$(HEADERS)`/`$(HEADERS_BONUS)` from `$(NAME)`/`$(BONUS_NAME)` and add them to `%.o` (or better, use `-MMD -MP` generated `.d` dependency files):
     ```makefile
     $(NAME): $(OBJS)
     	cc $(CFLAGS) $(OBJS) -o $@

     $(BONUS_NAME): $(BONUS_OBJS)
     	cc $(CFLAGS) $(BONUS_OBJS) -o $@

     %.o: %.c $(HEADERS)
     	cc $(CFLAGS) -c $< -o $@
     ```
     (Or generate per-file deps with `CFLAGS = -Wall -Wextra -Werror -MMD -MP` and `-include $(OBJS:.o=.d) $(BONUS_OBJS:.o=.d)`.)
2. **Incomplete `.PHONY` (line 41):** Only `clean` is listed.
   - **Fix:** `.PHONY: all bonus clean fclean re`
3. **`HEADERS_BONUS` mismatch (line 17):** Missing `parser.h` (included by `parser_utils.c` and `parser_utils2.c`) and `ft_math.h` (if keeping `ft_math.c`); includes `push_swap.h` which is no longer used in bonus now that `stack_utils2.c` is removed.
4. **Unused `ft_math.c` in `BONUS_SRC` (line 9):** Nothing in `checker` calls `ft_sqrt` or `ft_ullpower`. Remove `ft_math.c` from `BONUS_SRC`.

---

## 4. Unused / Redundant Header Includes

- [algos.h](file:///home/dragon/DragonLab/Github/push_swap/algos.h#L17): `ft_math.h` is already transitively included via `push_swap.h -> bench.h -> ft_dprintf.h -> ft_convert.h -> ft_math.h`.
- [parser.c](file:///home/dragon/DragonLab/Github/push_swap/parser.c#L14): `#include "defs.h"` is redundant (`parser.h -> gen_utils.h -> defs.h`).
- [rotate_op_bonus.c](file:///home/dragon/DragonLab/Github/push_swap/rotate_op_bonus.c#L14): `#include "ops.h"` is redundant (`checker_bonus.h` already includes `ops.h`).
- [stack_utils2.c](file:///home/dragon/DragonLab/Github/push_swap/stack_utils2.c#L13): `#include "stack_utils.h"` is redundant (`push_swap.h` already includes `stack_utils.h`).
- [gen_utils.h](file:///home/dragon/DragonLab/Github/push_swap/gen_utils.h#L17): `#include "ft_string.h"` is only needed by `gen_utils.c`, not `gen_utils.h`.

---

## 5. Dead Code

- **Dangling declaration (no definition anywhere):**
  - `ft_isdigit` in [ft_string.h](file:///home/dragon/DragonLab/Github/push_swap/ft_string.h#L27) (the implementation was removed from `ft_string3.c`, leaving only the prototype).
  - **Fix:** Remove the prototype from `ft_string.h`.
- **Unreachable / never-read code:**
  - `INVALID_STG` in [defs.h](file:///home/dragon/DragonLab/Github/push_swap/defs.h#L70) is assigned in `parser.c` line 32 but never read anywhere.
  - `if (!holder) return (NULL);` in [ft_string3.c](file:///home/dragon/DragonLab/Github/push_swap/ft_string3.c#L22-L23) is always false.
  - `ft_math.c` is compiled into `checker` without being used.
  - `ss`, `rr`, `rrr` are never called in mandatory `push_swap`.
- **Minor typo:** [README.md](file:///home/dragon/DragonLab/Github/push_swap/README.md#L59) spells `Ressources` instead of `Resources`.
- **42 Norm indentation:** Several lines in `ops.c`, `checker_bonus.c`, `parser.c`, and `*_op_bonus.c` use spaces instead of tabs for indentation.
