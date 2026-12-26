#!/usr/bin/env python3
"""Draws logo.svg and logo.png. Needs rsvg-convert.
Everything is drawn here from simple shapes. Nothing comes from the game."""
import pathlib, subprocess

HERE = pathlib.Path(__file__).resolve().parent
YELLOW, WHITE, ORANGE, BLUE = ("#ffbe3d", "#f7a917", "#c47a08"), ("#ffffff", "#eee3cb", "#cdbd9b"), ("#ff8a3c", "#ec6f1c", "#b84f0c"), ("#6bb4dc", "#4798c6", "#2d739c")


def worker(x, y, s, hat, skin, shirt, hair=None, beard=None, glasses=False, bun=False):
    """Head and shoulders, seen from the front. x, y is the chin."""
    light, mid, dark = hat
    o = [f'<g transform="translate({x} {y}) scale({s})">']
    if bun:
        o.append(f'<path d="M-27 -40 Q-35 0 -25 12 L25 12 Q35 0 27 -40 Z" fill="{hair}"/>')
    # shoulders, vest and its bright bands
    o.append(f'<path d="M-50 92 L-50 40 Q-48 16 -22 12 L22 12 Q48 16 50 40 L50 92 Z" fill="{shirt}"/>')
    o.append('<path d="M-33 92 L-33 14 L-15 11 L0 40 L15 11 L33 14 L33 92 Z" fill="#f26a1b"/>')
    o.append('<path d="M-29 13.4 L-20 12 L-20 92 L-29 92 Z M29 13.4 L20 12 L20 92 L29 92 Z M-33 62 H33 V72 H-33 Z" fill="#ffe98a"/>')
    # neck and face
    o.append(f'<path d="M-11 -6 H11 V14 Q0 27 -11 14 Z" fill="{skin[1]}"/>')
    o.append(f'<path d="M-25 -42 H25 V-22 Q24 2 0 6 Q-24 2 -25 -22 Z" fill="{skin[0]}"/>')
    if hair and not bun:
        o.append(f'<path d="M-26 -42 H-20 L-21 -24 H-25 Z M26 -42 H20 L21 -24 H25 Z" fill="{hair}"/>')
    if beard:
        o.append(f'<path d="M-25 -24 Q-22 -16 -12 -17 Q0 -20 12 -17 Q22 -16 25 -24 Q25 8 0 11 Q-25 8 -25 -24 Z" fill="{beard}"/>')
    # eyes and smile
    if glasses:
        o.append('<path d="M-21 -36 H21 V-28 Q20 -22 11 -22 Q3 -22 0 -29 Q-3 -22 -11 -22 Q-20 -22 -21 -28 Z" fill="#26343b"/><path d="M-17 -33 H-9 L-14 -26 Z M6 -33 H14 L9 -26 Z" fill="#6f97a5"/>')
    else:
        o.append('<circle cx="-10" cy="-28" r="3.2" fill="#2b2320"/><circle cx="10" cy="-28" r="3.2" fill="#2b2320"/>')
    o.append(f'<path d="M-9 -11 Q0 -2 9 -11 Z" fill="{"#fff6e6" if beard else "#7a2f22"}"/>')
    # hard hat: shell, ridge, brim
    o.append(f'<path d="M-30 -44 Q-31 -82 0 -83 Q31 -82 30 -44 Z" fill="{mid}"/><path d="M-30 -44 Q-31 -82 0 -83 L-6 -83 Q-16 -70 -15 -44 Z" fill="{light}"/>')
    o.append(f'<path d="M-7 -44 L-6 -88 Q0 -91 6 -88 L7 -44 Z" fill="{light}"/><path d="M7 -44 L6 -88 L3 -89.6 L3 -44 Z" fill="{dark}"/>')
    o.append(f'<rect x="-36" y="-49" width="72" height="11" rx="5.5" fill="{light}"/><path d="M-34 -41 H34 Q33 -38 30.500 -38 H-30.500 Q-33 -38 -34 -41 Z" fill="{dark}"/>')
    o.append('</g>')
    return "\n".join(o)


PALE, TAN, BROWN, DEEP = ("#f6cda6", "#d9a67c"), ("#e2a876", "#bd8152"), ("#a9683f", "#85492a"), ("#70432b", "#54301e")


def crew(cx, base, k):
    """Five in front of each other: the four everyone knows, and then some."""
    def at(dx, dy, s, *a, **kw): return worker(cx + dx * k, base + dy * k, s * k, *a, **kw)
    return "\n".join([
        at(-78, -26, .80, WHITE, DEEP, "#2f5d86", hair="#1d1512"),
        at(78, -26, .80, BLUE, PALE, "#8b3a3a", beard="#a8562a"),
        at(0, -44, .82, ORANGE, TAN, "#3b6b45", hair="#3a2418", bun=True),
        at(-42, 16, .95, YELLOW, PALE, "#7f2f2f", hair="#5a3a20", glasses=True),
        at(42, 16, .95, WHITE, BROWN, "#35597a", beard="#2a1a12"),
    ])


icon = f'''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 256 256">
<title>Big Crew</title>
<defs><clipPath id="c"><rect x="4" y="4" width="248" height="248" rx="52"/></clipPath></defs>
<g clip-path="url(#c)">
<rect width="256" height="256" fill="#1b6e3c"/>
<path d="M0 150 L60 112 L118 140 L186 104 L256 142 V256 H0 Z" fill="#165a31"/>
{crew(128, 168, 1.08)}
<path d="M0 226 L40 220 L92 227 L150 219 L204 227 L256 220 V256 H0 Z" fill="#8a4826"/>
<path d="M0 226 L40 220 L92 227 L150 219 L204 227 L256 220 V226 L204 233 L150 225 L92 233 L40 226 L0 232 Z" fill="#b56a42"/>
</g></svg>
'''
(HERE / "logo.svg").write_text(icon)
subprocess.run(["rsvg-convert", "-w", "512", str(HERE / "logo.svg"), "-o", str(HERE / "logo.png")], check=True)
