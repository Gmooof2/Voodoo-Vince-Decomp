"""Shared line lexer for the src baseline census (read-only; partner.src-baseline, 9.4).

lex(path) -> list of Line, one per physical line (1-based .no):
  raw       the line text (no newline)
  code      code with // and /* */ comments removed and string/char literal bodies blanked to ""
  ctext     text after the first // outside a string or block comment ('' if none)
  has_lc    True when the line has a // comment
  own       True when the line is only a // comment (code is blank)
  in_block  True when any part of the line is inside a /* */ comment
  pp        preprocessor directive word ('if','ifdef','ifndef','elif','else','endif','include','define',...) or ''
  nm        True when the line is inside a NON_MATCHING draft region: the if-branch of `#ifdef NON_MATCHING`
            or the else-branch of `#ifndef NON_MATCHING`, at any nesting depth; the opener and the closing
            #endif/#else lines of a draft branch count as inside it
  nm_frame  the kind of the innermost NON_MATCHING frame that is open ('ifdef','ifndef') or ''
  else_in_nm True when this line is an #else/#elif whose own frame is a NON_MATCHING frame
"""
import re

PP_RE = re.compile(r"^\s*#\s*(\w+)")
NM_IFDEF = re.compile(r"^\s*#\s*ifdef\s+NON_MATCHING\b|^\s*#\s*if\s+defined\s*\(?\s*NON_MATCHING\b")
NM_IFNDEF = re.compile(r"^\s*#\s*ifndef\s+NON_MATCHING\b|^\s*#\s*if\s+!\s*defined\s*\(?\s*NON_MATCHING\b")


class Line:
    __slots__ = ("no", "raw", "code", "ctext", "has_lc", "own", "in_block", "pp", "nm", "nm_frame", "else_in_nm")


def _strip(raw, in_block):
    """-> (code, ctext, has_lc, touched_block, in_block_after)"""
    out = []
    i, n = 0, len(raw)
    touched = in_block
    ctext, has_lc = "", False
    while i < n:
        if in_block:
            j = raw.find("*/", i)
            if j < 0:
                i = n
                break
            in_block = False
            i = j + 2
            out.append(" ")
            continue
        c = raw[i]
        if c == "/" and i + 1 < n and raw[i + 1] == "/":
            ctext, has_lc = raw[i + 2:], True
            break
        if c == "/" and i + 1 < n and raw[i + 1] == "*":
            in_block, touched = True, True
            i += 2
            continue
        if c in "\"'":
            q = c
            j = i + 1
            while j < n:
                if raw[j] == "\\":
                    j += 2
                    continue
                if raw[j] == q:
                    break
                j += 1
            out.append(q + q)
            i = j + 1
            continue
        out.append(c)
        i += 1
    return "".join(out), ctext, has_lc, touched, in_block


def lex(path):
    with open(path, encoding="utf-8", errors="replace", newline="") as f:
        text = f.read()
    raws = text.split("\n")
    if raws and raws[-1] == "":
        raws.pop()
    lines = []
    in_block = False
    stack = []  # frames: [kind, branch_is_draft]; kind in ('ifdef','ifndef','other')
    for k, raw in enumerate(raws, 1):
        raw = raw.rstrip("\r")
        code, ctext, has_lc, touched, in_block = _strip(raw, in_block)
        L = Line()
        L.no, L.raw, L.code, L.ctext, L.has_lc = k, raw, code, ctext, has_lc
        L.own = has_lc and code.strip() == ""
        L.in_block = touched
        m = PP_RE.match(code)
        L.pp = m.group(1) if m else ""
        L.else_in_nm = False
        before = any(f[1] for f in stack)
        if L.pp in ("if", "ifdef", "ifndef"):
            if NM_IFDEF.match(code):
                stack.append(["ifdef", True])
            elif NM_IFNDEF.match(code):
                stack.append(["ifndef", False])
            else:
                stack.append(["other", False])
            L.nm = before or stack[-1][1]
        elif L.pp in ("else", "elif") and stack:
            fr = stack[-1]
            if fr[0] in ("ifdef", "ifndef"):
                L.else_in_nm = True
                was = fr[1]
                fr[1] = not fr[1] if L.pp == "else" else False
                L.nm = before or fr[1] or was
            else:
                L.nm = before
        elif L.pp == "endif" and stack:
            stack.pop()
            L.nm = before
        else:
            L.nm = before
        nmf = [f[0] for f in stack if f[0] != "other"]
        L.nm_frame = nmf[-1] if nmf else ""
        lines.append(L)
    return lines
