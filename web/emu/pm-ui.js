// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Juan Ignacio Antonucci (Juan Jiant)
// (pm) The emulator page's Project Manager: the device's projects and user presets, each one SAVEd from what plays,
// LOADed, RENAMEd, COPIED / MOVED / DELETED, kept as a file (DOWNLOAD, SHARE on a phone, IMPORT), sent to the hardware and
// fetched from it (Web MIDI; without it, as on iPhone, the files only); several presets as one bank file. The device is
// its adapter's (pm.js says what one is; JIANT FM's: pm-fm.js): nothing here knows a protocol, a slot count or a format,
// so JIANT BYTE's page mounts this same panel with its own adapter. English and Spanish (the transfer panel's switch).
//   const pm = mountPM(document.getElementById("pm"), adapter);   // a <details>: nothing is read until it is opened
//   pm.attach(node);                                               // once the emulator is on (its AudioWorkletNode)
// The page imports this file when the <details> is first opened (index.html, index-additive.html, devices.html): closed,
// it costs nothing.
import * as PM from "./pm.js";

const T = {
  en: {
    title: "Project manager", projects: "Projects", presets: "Presets", emu: "Emulator", off: "switch the emulator on first",
    hw: (d) => d, notConn: "not connected", connect: (d) => `Connect ${d}`, reconnect: "Reconnect", refresh: "Refresh",
    empty: "(empty)", noName: "(no name)", open: "OPEN", draft: "GEN draft", unavailable: "This device's emulator has no project library: use the FM-1 or SMK-37 panel (the same music in this browser).",
    save: "Save here", load: "Load", rename: "Rename", copy: "Copy to…", move: "Move to…", remove: "Delete",
    download: "Download", share: "Share", importF: "Import file", send: (d) => `Send to ${d}`, get: (d) => `Get from ${d}`,
    bank: "Bank", all: "All", none: "None", selected: (n) => `${n} selected`, saveBank: "Download bank", shareBank: "Share bank", importBank: "Import bank",
    sendBank: (d) => `Send bank to ${d}`, getBank: (d) => `Get bank from ${d}`,
    nameQ: (what) => `Name for ${what}`, ok: "OK", cancel: "Cancel", replace: "Replace", go: "Go",
    targetQ: (what, where) => `${what} to which slot ${where}?`, onEmu: "in the emulator", onHw: (d) => `on the ${d}`,
    fromQ: (d) => `Which ${d} slot?`, into: "into", leaveOut: "— leave out —", replaces: (n) => `replaces “${n}”`, free: "empty slot",
    confirmQ: (where) => `This replaces ${where}:`, keepCopy: "Download a copy of what it replaces first",
    delQ: (what) => `Delete ${what}? It cannot be undone (download it first to keep it).`,
    bankQ: (n, name) => `Bank “${name}”: ${n} presets. Pick which ones and where:`,
    project: (n) => `PROJECT ${n}`, preset: (n) => `preset ${n}`,
    working: "Working…", reading: "Reading", writing: "Writing", verifying: "Verifying…",
    done: "Done.", saved: (w) => `Saved: ${w}.`, loaded: (w) => `Loaded: ${w}.`, renamed: (w) => `Renamed: ${w}.`,
    copied: (a, b) => `Copied ${a} to ${b}.`, moved: (a, b) => `Moved ${a} to ${b}.`, removed: (w) => `Deleted ${w}.`,
    downloaded: (f) => `Downloaded ${f}.`, shared: (f) => `Shared ${f}.`, imported: (w) => `Imported into ${w}, verified.`,
    sent: (w, d) => `Sent to the ${d}: ${w}, written and verified.`, got: (w) => `Got it into ${w}, written and verified.`,
    bankDone: (n, where) => `${n} presets written ${where}, verified.`, shareReady: "The file is ready:", shareNow: "Share now",
    noMidi: (d) => `No Web MIDI in this browser (iPhone / iPad): the files only. To move things to the ${d}, download them here and open them in JIANT Studio or this page on a computer.`,
    help: (d, x) => `Save, load and rename what you make here; keep it as files (.${x} projects open in JIANT Studio); send it to your ${d} over USB (Chrome or Edge on a computer, Chrome on Android with OTG).`,
    err: {
      refused: "The device refused it (the open project can't be the target or be moved; stop the generator's draft by saving it first).",
      occupied: "That slot holds something: confirm to replace it.", flash: "The device could not write its flash. Try again.",
      playing: "The device did not stop playing. Stop it and try again.", empty: "That slot is empty.",
      isOpen: "It is the open project already.", noSave: "This emulator build has no SAVE / LOAD of projects (reload the page).",
      noName: "Give it a name.", file: (m) => `Not a file this panel reads (${m}).`, wrongKind: (k) => `That is a ${k} file: import it from its own list.`,
      twice: (n) => `Two presets into slot ${n}: pick another one.`, noreply: "The device did not answer.",
      nomidi: "This browser has no Web MIDI.", denied: "MIDI access was not allowed (allow MIDI with SysEx for this site).",
      notfound: "No device answered. Plug it in over USB, switch it on, close other pages using it, and try again.",
      fwOld: (v) => `Its firmware (${v || "?"}) is too old for this: update it with the installer first.`,
      fwOldFormat: (v) => `Its firmware (${v}) stores projects in an older format: update it with the installer first (presets still go).`,
      emuOld: () => "The device is newer than this emulator: reload the page.",
      partial: () => "The transfer stopped half-way: some of it is new, some old. Reconnect and do it again.",
      lost: "The connection dropped before anything was written: nothing changed. Reconnect and try again.",
      verify: (m) => `Written, but the read-back does not match (${m}). Try again.`,
      busy: "Something is running: wait for it.", other: (m) => `Error: ${m}`,
    },
  },
  es: {
    title: "Gestor de proyectos", projects: "Proyectos", presets: "Presets", emu: "Emulador", off: "primero encendé el emulador",
    hw: (d) => d, notConn: "no conectado", connect: (d) => `Conectar ${d}`, reconnect: "Reconectar", refresh: "Actualizar",
    empty: "(vacío)", noName: "(sin nombre)", open: "ABIERTO", draft: "borrador GEN", unavailable: "El emulador de este equipo no tiene biblioteca de proyectos: usá el panel del FM-1 o del SMK-37 (la misma música en este navegador).",
    save: "Guardar acá", load: "Cargar", rename: "Renombrar", copy: "Copiar a…", move: "Mover a…", remove: "Borrar",
    download: "Descargar", share: "Compartir", importF: "Importar archivo", send: (d) => `Enviar al ${d}`, get: (d) => `Traer del ${d}`,
    bank: "Banco", all: "Todos", none: "Ninguno", selected: (n) => `${n} elegidos`, saveBank: "Descargar banco", shareBank: "Compartir banco", importBank: "Importar banco",
    sendBank: (d) => `Enviar banco al ${d}`, getBank: (d) => `Traer banco del ${d}`,
    nameQ: (what) => `Nombre para ${what}`, ok: "OK", cancel: "Cancelar", replace: "Reemplazar", go: "Dale",
    targetQ: (what, where) => `¿${what} a qué lugar ${where}?`, onEmu: "del emulador", onHw: (d) => `del ${d}`,
    fromQ: (d) => `¿Qué lugar del ${d}?`, into: "a", leaveOut: "— no cargar —", replaces: (n) => `reemplaza “${n}”`, free: "lugar vacío",
    confirmQ: (where) => `Esto reemplaza ${where}:`, keepCopy: "Descargar antes una copia de lo que reemplaza",
    delQ: (what) => `¿Borrar ${what}? No se puede deshacer (descargalo antes para conservarlo).`,
    bankQ: (n, name) => `Banco “${name}”: ${n} presets. Elegí cuáles y dónde:`,
    project: (n) => `el PROYECTO ${n}`, preset: (n) => `el preset ${n}`,
    working: "Trabajando…", reading: "Leyendo", writing: "Escribiendo", verifying: "Verificando…",
    done: "Listo.", saved: (w) => `Guardado: ${w}.`, loaded: (w) => `Cargado: ${w}.`, renamed: (w) => `Renombrado: ${w}.`,
    copied: (a, b) => `Copiado ${a} a ${b}.`, moved: (a, b) => `Movido ${a} a ${b}.`, removed: (w) => `Borrado ${w}.`,
    downloaded: (f) => `Descargado ${f}.`, shared: (f) => `Compartido ${f}.`, imported: (w) => `Importado en ${w}, verificado.`,
    sent: (w, d) => `Enviado al ${d}: ${w}, escrito y verificado.`, got: (w) => `Traído a ${w}, escrito y verificado.`,
    bankDone: (n, where) => `${n} presets escritos ${where}, verificados.`, shareReady: "El archivo está listo:", shareNow: "Compartir ahora",
    noMidi: (d) => `Este navegador no tiene Web MIDI (iPhone / iPad): solo archivos. Para pasarlos al ${d}, descargalos acá y abrilos en JIANT Studio o en esta página en una computadora.`,
    help: (d, x) => `Guardá, cargá y renombrá lo que hacés acá; conservalo en archivos (los .${x} se abren en JIANT Studio); mandalo a tu ${d} por USB (Chrome o Edge en una computadora, Chrome en Android con OTG).`,
    err: {
      refused: "El equipo lo rechazó (el proyecto abierto no puede ser el destino ni moverse; si es un borrador del generador, guardalo antes).",
      occupied: "Ese lugar tiene algo: confirmá para reemplazarlo.", flash: "El equipo no pudo escribir su memoria. Probá de nuevo.",
      playing: "El equipo no dejó de reproducir. Detenelo y probá de nuevo.", empty: "Ese lugar está vacío.",
      isOpen: "Ya es el proyecto abierto.", noSave: "Este emulador no tiene GUARDAR / CARGAR de proyectos (recargá la página).",
      noName: "Ponele un nombre.", file: (m) => `No es un archivo que este panel lea (${m}).`, wrongKind: (k) => `Es un archivo de ${k}: importalo desde su propia lista.`,
      twice: (n) => `Dos presets al lugar ${n}: elegí otro.`, noreply: "El equipo no respondió.",
      nomidi: "Este navegador no tiene Web MIDI.", denied: "No se permitió el acceso MIDI (permití MIDI con SysEx para este sitio).",
      notfound: "Ningún equipo respondió. Conectalo por USB, encendelo, cerrá otras páginas que lo usen y probá de nuevo.",
      fwOld: (v) => `Su firmware (${v || "?"}) es demasiado viejo para esto: actualizalo primero con el instalador.`,
      fwOldFormat: (v) => `Su firmware (${v}) guarda los proyectos en un formato más viejo: actualizalo primero con el instalador (los presets sí pasan).`,
      emuOld: () => "El equipo es más nuevo que este emulador: recargá la página.",
      partial: () => "La transferencia se cortó a la mitad: una parte quedó nueva y otra vieja. Reconectá y hacelo de nuevo.",
      lost: "La conexión se cortó antes de escribir nada: no cambió nada. Reconectá y probá de nuevo.",
      verify: (m) => `Se escribió, pero la lectura de control no coincide (${m}). Probá de nuevo.`,
      busy: "Hay algo en curso: esperá.", other: (m) => `Error: ${m}`,
    },
  },
};

const CSS = `
.pm-body { --pm-acc: #ff7a1a; --pm-line: var(--edge, #3a3a3e); color: var(--fg, #111); font-size: 13px; }
.pm-body .pm-bar { display: flex; flex-wrap: wrap; gap: 6px 10px; align-items: center; margin: 8px 0; }
.pm-body .pm-tabs { display: flex; gap: 0; border: 1px solid var(--pm-line); }
.pm-body .pm-tabs button { flex: 1 1 0; background: transparent; color: var(--fg, #111); border: 0; padding: 8px 14px; }
.pm-body .pm-tabs button[aria-pressed="true"] { background: var(--fg, #111); color: var(--bg, #fff); }
.pm-body button { font: inherit; min-height: 36px; padding: 6px 12px; background: #fff; color: #000; border: 1px solid #fff; cursor: pointer; }
.pm-body button.ghost { background: transparent; color: var(--fg, #111); border-color: var(--pm-line); }
.pm-body button.go { font-weight: 700; letter-spacing: .03em; }
.pm-body button.hot { background: var(--pm-acc); border-color: var(--pm-acc); color: #000; }
.pm-body button:disabled { opacity: .35; cursor: default; }
.pm-body .pm-list { list-style: none; margin: 6px 0; padding: 0; border-top: 1px solid var(--pm-line); }
.pm-body .pm-row { border-bottom: 1px solid var(--pm-line); }
.pm-body .pm-item { display: grid; grid-template-columns: auto 2.2em 1fr auto; gap: 8px; align-items: center; width: 100%; padding: 8px 4px;
  background: transparent; color: inherit; border: 0; text-align: left; min-height: 44px; }
.pm-body .pm-item .num { font: 600 12px ui-monospace, Menlo, monospace; opacity: .8; }
.pm-body .pm-item .nm { overflow: hidden; text-overflow: ellipsis; white-space: nowrap; font-weight: 600; }
.pm-body .pm-item .nm.none { font-weight: 400; opacity: .6; }
.pm-body .pm-item .meta { font: 11px ui-monospace, Menlo, monospace; opacity: .8; white-space: nowrap; }
.pm-body .pm-item .tag { color: #000; background: var(--pm-acc); padding: 0 5px; margin-left: 6px; font: 700 10px ui-monospace, Menlo, monospace; }
.pm-body .pm-item input { width: 20px; height: 20px; margin: 0; accent-color: var(--pm-acc); }
.pm-body .pm-row.sel { background: rgba(255, 122, 26, .10); box-shadow: inset 3px 0 0 var(--pm-acc); }
.pm-body .pm-acts { display: flex; flex-wrap: wrap; gap: 6px; padding: 0 4px 10px; }
.pm-body .pm-dlg { border: 1px solid var(--pm-acc); padding: 8px 10px; margin: 8px 0; }
.pm-body .pm-dlg input[type=text], .pm-body .pm-dlg select { font: inherit; min-height: 36px; max-width: 100%; box-sizing: border-box; }
.pm-body .pm-dlg input[type=text] { width: 16em; text-transform: uppercase; }
.pm-body .pm-map { display: grid; grid-template-columns: auto 1fr auto; gap: 6px 8px; align-items: center; margin: 6px 0; }
.pm-body .pm-map select { min-width: 0; }
.pm-body progress { width: 100%; height: 8px; accent-color: var(--pm-acc); }
.pm-body .msg { margin: 6px 0; white-space: pre-line; }
.pm-body .msg.bad { color: #b3261e; font-weight: 600; }
.pm-body .msg.good { font-weight: 600; }
.pm-body small { opacity: .8; }
@media (max-width: 560px) {
  .pm-body .pm-acts button { flex: 1 1 calc(50% - 6px); }
  .pm-body .pm-bar.bank button { flex: 1 1 calc(50% - 6px); }
  .pm-body .pm-dlg input[type=text] { width: 100%; }
}
`;

const ios = () => typeof navigator !== "undefined" && (/iPad|iPhone|iPod/.test(navigator.userAgent) || (navigator.platform === "MacIntel" && navigator.maxTouchPoints > 1));

export function mountPM(root, adapter, opt = {}) {
  let lang = (() => { try { return localStorage.getItem("jiant-emu-lang"); } catch { return null; } })() ||
             ((opt.lang || navigator.language || "en").slice(0, 2) === "es" ? "es" : "en");
  if (!T[lang]) lang = "en";
  const t = () => T[lang], D = adapter.device;
  if (!document.getElementById("pm-css")) { const st = document.createElement("style"); st.id = "pm-css"; st.textContent = CSS; document.head.append(st); }
  for (const ev of ["keydown", "keyup"]) root.addEventListener(ev, (e) => e.stopPropagation());   // (the page's keys play the emulator)
  const midi = typeof navigator !== "undefined" && !!navigator.requestMIDIAccess;
  const S = { emu: null, hw: null, hwInfo: null, access: null, tab: "project", lists: {}, hwLists: {}, sel: null, picked: new Set(),
              busy: false, msg: "", kind: "", dlg: null, progress: null, unavailable: false };
  const body = document.createElement("div");
  body.className = "pm-body";
  root.append(body);

  const h = (tag, attrs = {}, ...kids) => {
    const e = document.createElement(tag);
    for (const [k, v] of Object.entries(attrs)) {
      if (k.startsWith("on")) e.addEventListener(k.slice(2), v);
      else if (k === "value") e.value = v;
      else if (v === true) e.setAttribute(k, "");
      else if (v !== false && v != null) e.setAttribute(k, v);
    }
    for (const k of kids.flat()) if (k != null && k !== false) e.append(k);
    return e;
  };
  const btn = (label, fn, opts = {}) => h("button", { type: "button", class: opts.cls || "ghost", disabled: !!opts.off || S.busy, onclick: fn, "data-act": opts.act }, label);
  const fileIn = h("input", { type: "file", hidden: true });
  const what = (kind, n) => kind === "project" ? t().project(n + 1) : t().preset(n + 1);
  const list = () => S.lists[S.tab] || null;
  const caps = (side) => side ? adapter.caps(side)[S.tab] : {};

  // ------------------------------------------------------------------ drawing
  function render() {
    const L = t(), on = !!S.emu, k = S.tab, items = list(), sum = root.querySelector("summary");
    if (sum) sum.textContent = L.title;
    body.replaceChildren(...[
      h("div", { class: "pm-bar" },
        h("div", { class: "pm-tabs", role: "tablist" },
          ...["project", "preset"].map((x) => h("button", { type: "button", "aria-pressed": String(k === x), disabled: S.busy, onclick: () => { S.tab = x; S.sel = null; S.dlg = null; run(() => refresh()); } }, x === "project" ? L.projects : L.presets))),
        h("small", {}, h("b", {}, L.emu + ": "), on ? (S.emu.version || "…") : L.off),
        midi ? h("small", {}, h("b", {}, D + ": "), S.hw ? S.hwInfo : L.notConn) : null,
        midi ? btn(S.hw ? L.reconnect : L.connect(D), () => run(() => connect(!!S.hw)), { off: !on, act: "connect" }) : null,
        btn(L.refresh, () => run(() => refresh(true)), { off: !on, act: "refresh" }),
        btn(lang === "es" ? "EN" : "ES", () => { lang = lang === "es" ? "en" : "es"; try { localStorage.setItem("jiant-emu-lang", lang); } catch {} render(); }, { act: "lang" })),
      !midi ? h("p", {}, h("small", {}, L.noMidi(D))) : null,
      S.unavailable ? h("p", { class: "msg bad" }, L.unavailable) : null,
      k === "preset" && items ? bankBar() : null,
      S.dlg ? dialog() : null,
      S.progress ? h("progress", { max: 100, value: S.progress.v }) : null,
      S.progress?.text ? h("div", { class: "msg" }, S.progress.text) : null,
      S.msg ? h("div", { class: "msg " + S.kind, role: "status" }, S.msg) : null,
      items ? h("ul", { class: "pm-list" }, items.map(row)) : null,
      h("p", {}, h("small", {}, L.help(D, adapter.kinds.project.ext)))].filter(Boolean));
  }
  function row(it) {
    const L = t(), k = S.tab, sel = S.sel === it.n, c = caps(S.emu);
    const name = it.used ? (it.name || L.noName) : L.empty;
    const pick = k === "preset" ? h("input", { type: "checkbox", checked: S.picked.has(it.n), disabled: !it.used || S.busy, "aria-label": `${L.bank} ${it.n + 1}`,
      onclick: (e) => e.stopPropagation(), onchange: (e) => { e.target.checked ? S.picked.add(it.n) : S.picked.delete(it.n); render(); } }) : h("span");
    const head = h("button", { type: "button", class: "pm-item", "aria-expanded": String(sel), "data-slot": it.n, onclick: () => { S.sel = sel ? null : it.n; S.dlg = null; render(); } },
      pick, h("span", { class: "num" }, String(it.n + 1).padStart(2, "0")),
      h("span", { class: "nm" + (it.used ? "" : " none") }, name, it.open ? h("span", { class: "tag" }, it.draft ? L.draft : L.open) : null),
      h("span", { class: "meta" }, it.detail || ""));
    if (!sel) return h("li", { class: "pm-row" }, head);
    const empty = !it.used, n = it.n;
    const acts = [
      c.save ? btn(L.save, () => askName(k, n, it.name, "save"), { cls: "hot go", act: "save" }) : null,
      c.load ? btn(L.load, () => run(() => doLoad(k, n)), { off: empty || (it.open && !it.draft), cls: "go", act: "load" }) : null,
      c.rename ? btn(L.rename, () => askName(k, n, it.name, "rename"), { off: empty, act: "rename" }) : null,
      c.copy ? btn(L.copy, () => askTarget(k, n, "copy"), { off: empty, act: "copy" }) : null,
      c.move ? btn(L.move, () => askTarget(k, n, "move"), { off: empty || it.open, act: "move" }) : null,
      c.remove ? btn(L.remove, () => askDelete(k, n), { off: empty || it.open, act: "remove" }) : null,
      c.file ? btn(L.download, () => run(() => exportOne(k, n, false)), { off: empty, act: "download" }) : null,
      c.file ? btn(L.share, () => run(() => exportOne(k, n, true)), { off: empty, act: "share" }) : null,
      c.file ? btn(L.importF, () => pickFile(k, (f) => importOne(k, n, f)), { act: "import" }) : null,
      midi && c.send ? btn(L.send(D), () => askHwTarget(k, n), { off: empty || !S.emu, act: "send" }) : null,
      midi && c.send ? btn(L.get(D), () => askHwSource(k, n), { off: !S.emu, act: "get" }) : null,
    ].filter(Boolean);
    return h("li", { class: "pm-row sel" }, head, h("div", { class: "pm-acts" }, acts));
  }
  function bankBar() {
    const L = t(), n = S.picked.size, items = list();
    return h("div", { class: "pm-bar bank" },
      h("small", {}, h("b", {}, L.bank + ": "), L.selected(n)),
      btn(L.all, () => { items.forEach((it) => it.used && S.picked.add(it.n)); render(); }, { act: "all" }),
      btn(L.none, () => { S.picked.clear(); render(); }, { off: !n, act: "none" }),
      btn(L.saveBank, () => run(() => exportBank(false)), { off: !n, act: "bank-download" }),
      btn(L.shareBank, () => run(() => exportBank(true)), { off: !n, act: "bank-share" }),
      btn(L.importBank, () => pickFile("bank", (f) => askBankImport(f)), { act: "bank-import" }),
      midi ? btn(L.sendBank(D), () => askBankSend(), { off: !n, act: "bank-send" }) : null,
      midi ? btn(L.getBank(D), () => run(askBankGet), { act: "bank-get" }) : null);
  }

  // ------------------------------------------------------------------ the dialogs (one at a time, in the panel)
  function dialog() {
    const d = S.dlg, L = t();
    const box = (...kids) => h("div", { class: "pm-dlg", role: "dialog" }, ...kids);
    const cancel = btn(L.cancel, () => { S.dlg = null; render(); }, { act: "cancel" });
    if (d.type === "name") {
      const inp = h("input", { type: "text", maxlength: String(adapter.kinds[d.kind].nameMax || 12), value: d.value || "", "aria-label": L.nameQ(what(d.kind, d.n)), autocapitalize: "characters" });
      const go = () => { const v = PM.cleanName(inp.value, adapter.kinds[d.kind].nameMax || 12); S.dlg = null; run(() => d.go(v)); };
      inp.addEventListener("keydown", (e) => { if (e.key === "Enter") go(); });
      setTimeout(() => inp.focus(), 0);
      return box(h("div", {}, L.nameQ(what(d.kind, d.n))), h("div", { class: "pm-bar" }, inp, btn(L.ok, go, { cls: "go", act: "ok" }), cancel));
    }
    if (d.type === "target") {
      const sel = h("select", { "aria-label": d.title }, d.slots.map((it) => h("option", { value: it.n }, `${String(it.n + 1).padStart(2, "0")} · ${it.used ? (it.name || L.noName) : L.empty}`)));
      return box(h("div", {}, d.title), h("div", { class: "pm-bar" }, sel, btn(L.go, () => { const n = +sel.value; S.dlg = null; d.go(n); }, { cls: "go", act: "ok" }), cancel));
    }
    if (d.type === "confirm") {
      const keep = d.canKeep ? h("input", { type: "checkbox", checked: !!d.keep, onchange: (e) => { d.keep = e.target.checked; } }) : null;
      return box(h("div", {}, d.text), d.items?.length ? h("ul", {}, d.items.map((x) => h("li", {}, x))) : null,
        keep ? h("label", {}, keep, " " + L.keepCopy) : null,
        h("div", { class: "pm-bar" }, btn(d.goLabel || L.replace, () => { S.dlg = null; run(() => d.go(!!d.keep)); }, { cls: "hot go", act: "ok" }), cancel));
    }
    if (d.type === "map") {                              // which presets go where: [{ src, name }] -> a target each
      const targets = d.targets, opts = (cur) => [h("option", { value: -1, selected: cur < 0 }, L.leaveOut),
        ...targets.map((it) => h("option", { value: it.n, selected: it.n === cur }, `${L.into} ${String(it.n + 1).padStart(2, "0")} · ${it.used ? L.replaces(it.name || L.noName) : L.free}`))];
      return box(h("div", {}, d.title),
        h("div", { class: "pm-map" }, d.rows.flatMap((r) => [h("span", { class: "num" }, String(r.src + 1).padStart(2, "0")), h("b", {}, r.name),
          h("select", { "aria-label": r.name, "data-src": r.src, onchange: (e) => { d.choice[r.src] = +e.target.value; } }, opts(d.choice[r.src]))])),
        h("div", { class: "pm-bar" }, btn(L.go, () => { const c = { ...d.choice }; S.dlg = null; run(() => d.go(c)); }, { cls: "hot go", act: "ok" }), cancel));
    }
    if (d.type === "share") {
      return box(h("div", {}, L.shareReady, " ", h("b", {}, d.file.name)),
        h("div", { class: "pm-bar" }, btn(L.shareNow, () => { S.dlg = null; share(d.file, true).then(() => say(t().shared(d.file.name), "good"), () => {}); }, { cls: "hot go", act: "ok" }),
          btn(L.download, () => { S.dlg = null; download(d.file); say(t().downloaded(d.file.name), "good"); }, { act: "download" }), cancel));
    }
    return null;
  }
  function askName(kind, n, value, op) {
    S.dlg = { type: "name", kind, n, value, go: async (v) => {
      const items = list(), it = items && items[n];
      if (op === "rename") { if (!v && kind === "preset") throw new PM.PMError("noName"); await adapter.rename(S.emu, kind, n, v); await refresh(); say(t().renamed(`${what(kind, n)} “${v}”`), "good"); return; }
      if (it && it.used && !it.open) {                   // (saving over another project: asked first)
        S.dlg = { type: "confirm", text: t().confirmQ(t().onEmu), items: [`${what(kind, n)} “${it.name || t().noName}”`], canKeep: true, keep: false,
                  go: async (keep) => { if (keep) await exportOne(kind, n, false); await doSave(kind, n, v); } };
        render(); return;
      }
      await doSave(kind, n, v);
    } };
    render();
  }
  async function doSave(kind, n, v) { await adapter.save(S.emu, kind, n, v); await refresh(); say(t().saved(`${what(kind, n)}${v ? " “" + v + "”" : ""}`), "good"); }
  async function doLoad(kind, n) { await adapter.load(S.emu, kind, n); await refresh(); say(t().loaded(what(kind, n)), "good"); }
  function askTarget(kind, n, op) {
    const L = t(), items = list();
    const slots = items.filter((it) => it.n !== n && !(kind === "project" && it.open));
    S.dlg = { type: "target", title: L.targetQ(what(kind, n), L.onEmu), slots, go: (to) => {
      const it = items[to], go = async (keep) => {
        if (keep) await exportOne(kind, to, false);
        await (op === "move" ? adapter.move(S.emu, kind, n, to) : adapter.copy(S.emu, kind, n, to));
        await refresh(); S.sel = to;
        say((op === "move" ? L.moved : L.copied)(what(kind, n), what(kind, to)), "good");
      };
      if (it.used) { S.dlg = { type: "confirm", text: L.confirmQ(L.onEmu), items: [`${what(kind, to)} “${it.name || L.noName}”`], canKeep: true, keep: false, go }; render(); }
      else run(() => go(false));
    } };
    render();
  }
  function askDelete(kind, n) {
    S.dlg = { type: "confirm", text: t().delQ(`${what(kind, n)} “${list()[n].name || t().noName}”`), goLabel: t().remove, canKeep: true, keep: false,
              go: async (keep) => { if (keep) await exportOne(kind, n, false); await adapter.remove(S.emu, kind, n); await refresh(); S.sel = null; say(t().removed(what(kind, n)), "good"); } };
    render();
  }

  // ------------------------------------------------------------------ files
  const textFile = (name, obj) => new File([JSON.stringify(obj)], name, { type: "application/json" });
  function download(file) {
    const url = URL.createObjectURL(file), a = h("a", { href: url, download: file.name });
    document.body.append(a); a.click(); a.remove();
    setTimeout(() => URL.revokeObjectURL(url), 4000);
  }
  /* navigator.share with the file where the browser can (phones); else a download. A share the browser refuses for want
   * of the person's tap (the file took a moment to make): a "Share now" button, which shares at once */
  async function share(file, tapped = false) {
    if (!navigator.share || !navigator.canShare || !navigator.canShare({ files: [file] })) { download(file); return "download"; }
    try { await navigator.share({ files: [file], title: file.name }); return "share"; }
    catch (e) {
      if (e && e.name === "AbortError") throw e;
      if (!tapped && e && e.name === "NotAllowedError") { S.dlg = { type: "share", file }; render(); throw e; }
      download(file); return "download";
    }
  }
  async function deliver(file, viaShare) {
    if (!viaShare) { download(file); say(t().downloaded(file.name), "good"); return; }
    const how = await share(file).catch((e) => (e && (e.name === "AbortError" || e.name === "NotAllowedError") ? "none" : Promise.reject(e)));
    if (how !== "none") say((how === "share" ? t().shared : t().downloaded)(file.name), "good");
  }
  async function exportOne(kind, n, viaShare) {
    const it = list()[n], obj = await adapter.exportItem(S.emu, kind, n, progress());
    S.progress = null;
    await deliver(textFile(PM.fileName(adapter, kind, n, obj.name || it?.name), obj), viaShare);
  }
  function pickFile(kind, fn) {
    fileIn.accept = ios() ? "" : (adapter.kinds[kind].accept || "");
    fileIn.onchange = () => {
      const f = fileIn.files && fileIn.files[0];
      fileIn.value = "";
      if (!f) return;
      run(async () => {
        if (f.size > 4e6) throw new PM.PMError("file", "too large");
        const p = PM.parseFile(adapter, await f.text(), kind);
        await fn(p.file);
      });
    };
    fileIn.click();
  }
  async function importOne(kind, n, file) {
    const it = list()[n], go = async (keep) => {
      if (keep) await exportOne(kind, n, false);
      await adapter.importItem(S.emu, kind, n, file, progress());
      S.progress = null; await refresh();
      say(t().imported(what(kind, n)), "good");
    };
    if (it && it.used) { S.dlg = { type: "confirm", text: t().confirmQ(t().onEmu), items: [`${what(kind, n)} “${it.name || t().noName}” → “${file.name || "?"}”`], canKeep: true, keep: false, go }; render(); }
    else await go(false);
  }
  async function exportBank(viaShare) {
    const slots = [...S.picked].sort((a, b) => a - b), entries = await adapter.presets(S.emu, slots);
    const name = entries.length === 1 ? entries[0].name : "";
    const bank = PM.makeBank(adapter, adapter.firmware(S.emu), name || "BANK", entries);
    await deliver(textFile(PM.fileName(adapter, "bank", 0, name), bank), viaShare);
  }
  function askBankImport(bank) {
    const L = t(), choice = Object.fromEntries(bank.presets.map((e) => [e.slot, e.slot]));
    S.dlg = { type: "map", title: L.bankQ(bank.presets.length, bank.name), rows: bank.presets.map((e) => ({ src: e.slot, name: e.name })), targets: list(), choice,
              go: async (c) => { const plan = PM.bankPlan(bank, c); await adapter.putPresets(S.emu, plan, progress()); S.progress = null; await refresh();
                                 say(L.bankDone(plan.length, L.onEmu), "good"); } };
    render();
  }

  // ------------------------------------------------------------------ the hardware (Web MIDI)
  async function connect(fresh = false) {
    if (!midi) throw new PM.PMError("nomidi");
    S.progress = { v: 0, text: t().working }; render();
    if (!S.access) { try { S.access = await navigator.requestMIDIAccess({ sysex: true }); } catch (e) { throw new PM.PMError("denied", e?.message); } }
    const c = await adapter.connect(S.access, { fresh });
    S.hw = c.side; S.hwInfo = `${c.version}${c.bluetooth ? " (Bluetooth)" : ""}`; S.hwLists = {};
    S.access.onstatechange = () => render();
    S.progress = null;
  }
  async function ensureHw() { await connect(false); }      // (the page's link when it is still up: the adapter's)
  const hwList = async (kind) => (S.hwLists[kind] = await adapter.list(S.hw, kind));
  async function askHwTarget(kind, n) {
    await run(async () => {
      await ensureHw();
      const L = t(), targets = await hwList(kind);
      S.dlg = { type: "target", title: L.targetQ(what(kind, n), L.onHw(D)), slots: targets, go: (to) => {   // (any slot: the backup objects reach the open one too)
        const it = targets[to], go = async (keep) => {
          if (keep) await deliver(textFile(PM.fileName(adapter, kind, to, it.name), await adapter.exportItem(S.hw, kind, to, progress())), false);
          await adapter.send(S.emu, S.hw, kind, n, to, progress()); S.progress = null; await hwList(kind);
          say(L.sent(`${what(kind, n)} → ${what(kind, to)}`, D), "good");
        };
        S.dlg = { type: "confirm", text: it.used ? L.confirmQ(L.onHw(D)) : L.targetQ(what(kind, n), L.onHw(D)), items: [`${what(kind, to)}${it.used ? " “" + (it.name || L.noName) + "”" : " " + L.empty}`],
                  canKeep: it.used, keep: it.used, goLabel: it.used ? L.replace : L.go, go };
        render();
      } };
      render();
    });
  }
  async function askHwSource(kind, n) {
    await run(async () => {
      await ensureHw();
      const L = t(), sources = (await hwList(kind)).filter((it) => it.used);
      S.dlg = { type: "target", title: L.fromQ(D), slots: sources, go: (from) => {
        const it = list()[n], go = async (keep) => {
          if (keep) await exportOne(kind, n, false);
          await adapter.send(S.hw, S.emu, kind, from, n, progress()); S.progress = null; await refresh();
          say(L.got(what(kind, n)), "good");
        };
        if (it.used) { S.dlg = { type: "confirm", text: L.confirmQ(L.onEmu), items: [`${what(kind, n)} “${it.name || L.noName}”`], canKeep: true, keep: false, go }; render(); }
        else run(() => go(false));
      } };
      render();
    });
  }
  function askBankSend() {
    run(async () => {
      await ensureHw();
      const L = t(), targets = await hwList("preset"), mine = list(), slots = [...S.picked].sort((a, b) => a - b);
      S.dlg = { type: "map", title: L.sendBank(D), rows: slots.map((k) => ({ src: k, name: mine[k].name })), targets, choice: Object.fromEntries(slots.map((k) => [k, k])),
                go: async (c) => {
                  const pairs = slots.map((k) => [k, c[k] ?? -1]).filter(([, to]) => to >= 0);
                  if (new Set(pairs.map(([, to]) => to)).size !== pairs.length) throw new PM.PMError("twice", "");
                  await adapter.sendPresets(S.emu, S.hw, pairs, progress()); S.progress = null; await hwList("preset");
                  say(L.bankDone(pairs.length, L.onHw(D)), "good");
                } };
      render();
    });
  }
  async function askBankGet() {
    await ensureHw();
    const L = t(), sources = (await hwList("preset")).filter((it) => it.used);
    S.dlg = { type: "map", title: L.getBank(D), rows: sources.map((it) => ({ src: it.n, name: it.name })), targets: list(), choice: Object.fromEntries(sources.map((it) => [it.n, it.n])),
              go: async (c) => {
                const pairs = sources.map((it) => [it.n, c[it.n] ?? -1]).filter(([, to]) => to >= 0);
                if (new Set(pairs.map(([, to]) => to)).size !== pairs.length) throw new PM.PMError("twice", "");
                await adapter.sendPresets(S.hw, S.emu, pairs, progress()); S.progress = null; await refresh();
                say(L.bankDone(pairs.length, L.onEmu), "good");
              } };
  }

  // ------------------------------------------------------------------ running
  const say = (msg, kind = "") => { S.msg = msg; S.kind = kind; render(); };
  const progress = () => (done, total, phase) => {
    const p = Math.round(100 * done / Math.max(1, total));
    S.progress = { v: p, text: phase === "verify" ? t().verifying : `${phase === "read" ? t().reading : phase === "write" ? t().writing : t().working} ${p} %` };
    render();
  };
  function errorText(e) {
    const E = t().err, f = E[e?.code];
    if (typeof f === "function") return f(e.detail || e.kind || S.hw?.version || "");
    if (f) return f;
    if (/timed out|no reply/i.test(e?.message || "")) return E.noreply;
    return E.other(e?.message || String(e));
  }
  async function run(fn) {
    if (S.busy) { say(t().err.busy, "bad"); return; }
    S.busy = true; S.msg = ""; render();
    try { await fn(); }
    catch (e) {
      S.progress = null;
      if (!(e && (e.name === "AbortError" || e.name === "NotAllowedError"))) { say(errorText(e), "bad"); console.warn("JIANT project manager:", e); }
    }
    finally { S.busy = false; render(); }
  }
  /* the emulator's lists (both when asked: force) */
  async function refresh(force = false) {
    if (!S.emu || !root.open) return;
    try {
      for (const k of force ? ["project", "preset"] : [S.tab]) S.lists[k] = await adapter.list(S.emu, k);
      S.unavailable = false;
    } catch (e) {
      if (!S.lists[S.tab]) { S.unavailable = true; console.warn("JIANT project manager:", e); }
      else throw e;
    }
    if (S.hw && S.hwLists[S.tab]) await hwList(S.tab).catch(() => {});
    render();
  }

  root.addEventListener("toggle", () => { if (root.open) run(() => refresh()); });
  render();
  if (root.open) run(() => refresh());
  return {
    attach(node) {
      const ch = new MessageChannel();
      S.emu = adapter.emuSide(ch.port1);
      node.port.postMessage({ type: "edport", port: ch.port2 }, [ch.port2]);
      S.lists = {}; S.unavailable = false;
      setTimeout(() => run(() => refresh()), 250);
    },
    /* the emulator off (another device chosen): nothing listed until the next attach */
    detach() { S.emu = null; S.lists = {}; S.sel = null; S.dlg = null; S.msg = ""; S.unavailable = false; render(); },
    state: S, render, refresh,
  };
}
