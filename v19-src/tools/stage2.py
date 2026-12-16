
# ---------------- stage 2 ----------------
cut('void drawStatus(const String& msg) {', '  drawColorButton();\n  drawCharacter();\n}\n', """void drawStatus(const String& msg) {
  if (menuOpen || calibrating) { shownKind = SHOWN_STATUS; shownText = msg; return; }
  // v19: bold title + word-wrapped font-2 lines through the slot compositor (outlined, theme color), one pass.
  v19BuildMessage(msg.c_str());
  v19CommitFull(-1, true);
  v18Drawn = true; lepDrawn = false; jsonScreenReady = false;
  shownKind = SHOWN_STATUS;
  shownText = msg;
  drawColorButton();
  drawCharacter();
}
""")
cut('// v18.1 flash fix. v18.0 called clearScreen()', '  if (lepHit) { lepDrawn = false; drawCharacter(); }\n  shownKind = SHOWN_JSON;\n  shownText = j;\n  return true;\n}\n', """// v18.1 flash fix kept in v19: only the first draw of the status screen (jsonScreenReady == false) paints the whole
// screen; later 3 s polls rebuild the slots and recompose only the slots whose text or position changed
// (v19UpdateSlot: background + character + outline + text in one pass, nothing cleared first).
static void v19CopyStr(char* d, size_t n, const String& s) { strncpy(d, s.c_str(), n - 1); d[n - 1] = 0; }
bool drawStatusJson(const String& j) {
  if (menuOpen || calibrating) {
    if (jFind(j, "nodes", 0, -1) < 0 || jFind(j, "counts", 0, -1) < 0) return false;
    shownKind = SHOWN_JSON; shownText = j; return true;
  }
  // sanity check: the open-beta document always has these
  // ADJUST: if your firmware uses other top-level keys, change this check
  if (jFind(j, "nodes", 0, -1) < 0 || jFind(j, "counts", 0, -1) < 0) return false;

  static V19Status st;
  memset(&st, 0, sizeof st);
  int f, t;
  st.uptime = jNum(j, "uptime_s");
  st.hotspot = jNum(j, "hotspot") != 0; st.fan = jNum(j, "fan") != 0; st.wifiBle = jNum(j, "scan_mode") != 0;
  // session {name, running, on_card, seconds, records}
  if ((st.haveSession = jScope(j, "session", f, t))) {
    String nm = jRaw(j, "name", f, t); if (nm.length() == 0) nm = "-";
    v19CopyStr(st.name, 15, nm.substring(0, 14));
    st.running = jNum(j, "running", f, t) != 0; st.seconds = jNum(j, "seconds", f, t); st.records = jNum(j, "records", f, t);
  }
  // gnss {fix, lat, lon, alt_m, accuracy_m (only with fix), sats, quality, age_ms}
  if ((st.haveGnss = jScope(j, "gnss", f, t))) {
    st.fix = jNum(j, "fix", f, t) != 0; st.sats = jNum(j, "sats", f, t);
    if (st.fix) { v19CopyStr(st.lat, sizeof st.lat, jRaw(j, "lat", f, t)); v19CopyStr(st.lon, sizeof st.lon, jRaw(j, "lon", f, t)); }
  }
  // card {mounted, file, rows, saved, errors, free_mb}
  if ((st.haveCard = jScope(j, "card", f, t))) {
    st.mounted = jNum(j, "mounted", f, t) != 0; st.rows = jNum(j, "rows", f, t); st.saved = jNum(j, "saved", f, t);
    st.errors = jNum(j, "errors", f, t); st.freeMb = jNum(j, "free_mb", f, t);
  }
  // counts {scope, total, unique, identifiable, ap, ble, client, g2_4, g5, ...}
  if ((st.haveCounts = jScope(j, "counts", f, t))) {
    st.total = jNum(j, "total", f, t); st.unique = jNum(j, "unique", f, t); st.ident = jNum(j, "identifiable", f, t);
    st.ap = jNum(j, "ap", f, t); st.ble = jNum(j, "ble", f, t); st.client = jNum(j, "client", f, t);
    st.g24 = jNum(j, "g2_4", f, t); st.g5 = jNum(j, "g5", f, t);
  }
  // nodes [{id, link, state, records, frames, lost, ...}] -- first 9 shown, all counted for NODES UP
  int nf, nt;
  if ((st.haveNodes = jScope(j, "nodes", nf, nt))) {
    int p = nf + 1;
    while (p < nt) {
      int ob = j.indexOf('{', p);
      if (ob < 0 || ob >= nt) break;
      int oe = jEnd(j, ob);
      if (oe < 0) break;
      String s = jRaw(j, "state", ob, oe);
      if (s == "up") st.up++;
      if (st.shown < V19_NODE_ROWS) {
        V19Node& nd = st.node[st.shown++];
        nd.id = jNum(j, "id", ob, oe) + 1;
        v19CopyStr(nd.state, sizeof nd.state, s);
        nd.records = jNum(j, "records", ob, oe); nd.lost = jNum(j, "lost", ob, oe);
      }
      st.nNodes++;
      p = oe;
    }
  }
  const int hline = v19BuildDashboard(st);

  if (!jsonScreenReady || hline != v19Hline) {
    // first entry: whole screen in one pass (background, character, divider, text), then hamburger/battery
    v19CommitFull(hline, true);
    v18Drawn = true; lepDrawn = false;
    jsonScreenReady = true;
    shownKind = SHOWN_JSON;
    shownText = j;
    drawColorButton();
    drawCharacter();
    return true;
  }
  // later polls: recompose only the changed slots. Character untouched unless a slot overlaps the leprechaun.
  bool lepHit = false, chromeHit = false;
  int cx, cy, cw, ch; v19CharRect(cx, cy, cw, ch);
  for (int i = 0; i < V19_MAX; i++) {
    if (i == V19_MOOD) continue;
    int x0, y0, x1, y1;
    if (!v19UpdateSlot(i, v19New[i], true, x0, y0, x1, y1)) continue;
    if (charIndex == CHAR_LEP && x0 < cx + cw && x1 >= cx && y0 < cy + ch && y1 >= cy) lepHit = true;
    if (x1 >= HAM_X - 31 && y1 >= HAM_Y - 1 && y0 <= HAM_Y + HAM_H + 1) chromeHit = true;
  }
  if (chromeHit) drawColorButton();
  if (lepHit) { lepDrawn = false; drawCharacter(); }
  shownKind = SHOWN_JSON;
  shownText = j;
  return true;
}
""")
rep("""  rowSpr.setColorDepth(16);                                    // v18.1: one reusable status-line sprite
  rowSprOk = rowSpr.createSprite(ROW_SPR_W, ROW_SPR_H) != nullptr;
  if (!rowSprOk) Serial.println("rowSpr: no RAM, line repaint falls back to direct drawing");
""", "")
rep("""  if (colorIndex < 0 || colorIndex >= NEON_COUNT) colorIndex = 0;
""", """  if (colorIndex < 0 || colorIndex >= NEON_COUNT) colorIndex = 0;
  if (!prefs.getBool("v19th", false)) {        // v19: first boot applies the saved character's default theme once
    colorIndex = V19_CHAR_THEME[charIndex];
    prefs.putUChar("fg", (uint8_t)colorIndex);
    prefs.putBool("v19th", true);
  }
""")
rep("""  if (charIndex == CHAR_LEP) { ubx = spriteX + (LEP_W - BUBBLE_W) / 2; uby = spriteY - BUBBLE_ABOVE; }
  else charBoxPos(bx, by, ubx, uby);""", """  charBoxPos(bx, by, ubx, uby);                            // v19: above the bottom-left character""")
