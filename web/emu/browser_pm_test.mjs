// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Juan Ignacio Antonucci (Juan Jiant)
// (pm) The Project Manager in a real browser (Playwright's Chromium), on the site's emulator pages as the workflow builds
// them (EMU_DIR: that emu/, default build/emu):
//   node web/emu/browser_pm_test.mjs [out-dir-for-screenshots]
// navigator.requestMIDIAccess is a simulated FM-1 (fm1mock.mjs) whose firmware is a second felucca.wasm (its PROJECT 3
// saved by the device's own SAVE). Checks: nothing of the panel loaded until it is opened; SAVE / RENAME / COPY / MOVE /
// DELETE / LOAD of a project and a preset; DOWNLOAD (.jfm, Studio's keys) and IMPORT of it; SHARE (navigator.share with
// the File); a bank downloaded and imported into chosen slots; CONNECT, SEND TO and GET FROM the FM-1, a bank sent; the
// phone width (no sideways scroll) and a browser without Web MIDI (the files only); devices.html's SMK-37 and MPC.
import fs from "fs";
import http from "http";
import path from "path";
import { createRequire } from "module";
const require = createRequire(import.meta.url);
const { chromium } = require("playwright");

const ROOT = path.resolve(path.dirname(new URL(import.meta.url).pathname), "../..");
const OUT = process.argv[2] || null;
const EMU = process.env.EMU_DIR || path.join(ROOT, "build/emu");
const SITE = { "/emu/fm1mock.mjs": "web/emu/fm1mock.mjs", "/fm1backup.js": "web/fm1backup.js" };
const TYPES = { ".html": "text/html", ".js": "text/javascript", ".mjs": "text/javascript", ".wasm": "application/wasm", ".woff": "font/woff", ".json": "application/json" };
const asked = [];
const server = http.createServer((q, r) => {
  let u = decodeURIComponent(q.url.split("?")[0]);
  asked.push(u);
  if (u === "/emu/") u = "/emu/index.html";
  const file = SITE[u] ? path.join(ROOT, SITE[u]) : u.startsWith("/emu/") ? path.join(EMU, u.slice(5)) : null;
  if (!file || !fs.existsSync(file)) { r.writeHead(404); r.end(); return; }
  r.writeHead(200, { "content-type": TYPES[path.extname(file)] || "application/octet-stream" }); r.end(fs.readFileSync(file));
});
await new Promise((res) => server.listen(0, res));
const base = `http://127.0.0.1:${server.address().port}/emu/`;

let fails = 0;
const check = (what, ok) => { console.log(`browser-pm: ${what.padEnd(84)} ${ok ? "ok" : "FAIL"}`); if (!ok) fails++; };

/* the simulated FM-1: a second firmware; its PROJECT 3 "FM ONE" saved as the device saves (pm-api.h), a preset in 20 */
const FAKE = ({ midi }) => {
  if (!midi) { delete Navigator.prototype.requestMIDIAccess; return; }
  window.__shared = [];
  Object.defineProperty(navigator, "canShare", { value: (d) => !!(d && d.files && d.files.length), configurable: true });
  Object.defineProperty(navigator, "share", { value: async (d) => { window.__shared.push(...d.files.map((f) => ({ name: f.name, type: f.type, size: f.size }))); }, configurable: true });
  navigator.requestMIDIAccess = async () => {
    if (window.__fm1) return window.__fm1.access;
    const [{ wasmDevice, midiAccess }, { edServe, edVersion, pmServe }] = await Promise.all([import("./fm1mock.mjs"), import("./worklet.js")]);
    const { instance } = await WebAssembly.instantiate(await (await fetch("felucca.wasm")).arrayBuffer(), {});
    const ex = instance.exports; ex._initialize(); ex.web_nor_erase(); ex.web_seed(5); ex.web_boot();
    for (let i = 0; i < 12; i++) ex.web_render(1024);
    ex.web_gen(3, 42, 70, 2); for (let i = 0; i < 30; i++) ex.web_render(1024);
    pmServe(ex, { pm: "save", n: 2, name: "FM ONE" });
    edServe(ex, [8, 12, 1]); edServe(ex, [19, 19, ..."FM KEYS".split("").map((c) => c.charCodeAt(0)), 0]);
    const access = midiAccess(wasmDevice(ex, edServe, "JIANT " + edVersion(ex)), { name: "FM-1", delay: 1 });
    window.__fm1 = { ex, access, edServe };
    return access;
  };
};

async function page(browser, opt = {}) {
  const ctx = await browser.newContext({ viewport: opt.phone ? { width: 390, height: 844 } : { width: 1100, height: 900 }, deviceScaleFactor: 2,
                                         locale: opt.lang || "en-US", acceptDownloads: true, isMobile: !!opt.phone, hasTouch: !!opt.phone });
  const p = await ctx.newPage();
  p.on("pageerror", (e) => console.log("pageerror:", e.message));
  p.on("console", (m) => { if (m.type() === "error" || (m.type() === "warning" && /project manager/i.test(m.text()))) console.log("console:", m.text()); });
  await p.addInitScript(FAKE, { midi: opt.midi !== false });
  await p.goto(base + (opt.url || ""));
  return p;
}
async function switchOn(p, sel = "#go") {
  await p.click(sel);
  await p.waitForFunction(() => { const s = document.querySelector("#start, .start"); return !s || s.hidden; }, null, { timeout: 20000 });
}
const pm = "#pm";
const text = (p) => p.locator(pm).innerText();
const shot = async (p, name, full = false) => { if (OUT) { fs.mkdirSync(OUT, { recursive: true }); await (full ? p.screenshot({ path: path.join(OUT, name), fullPage: true }) : p.locator(pm).screenshot({ path: path.join(OUT, name) })); } };
const waitText = async (p, re, ms = 30000) => {
  try { await p.waitForFunction(([r, s]) => new RegExp(r).test(document.querySelector(s).innerText), [re.source, pm], { timeout: ms }); }
  catch (e) { console.log("panel:", await text(p)); throw e; }
};
const idle = (p) => p.waitForFunction((s) => !document.querySelector(s + " .pm-body button:disabled[data-act=refresh]"), pm, { timeout: 60000 });
const status = (p) => p.locator(`${pm} .msg[role=status]`).innerText().catch(() => "");
const row = (p, n) => p.locator(`${pm} .pm-item[data-slot="${n}"]`);
const act = (p, a) => p.locator(`${pm} .pm-row.sel [data-act="${a}"]`);
const dlg = (p, a) => p.locator(`${pm} .pm-dlg [data-act="${a}"]`);
async function open(p, n) { if ((await row(p, n).getAttribute("aria-expanded")) !== "true") await row(p, n).click(); }
async function nameIt(p, v) { await p.fill(`${pm} .pm-dlg input[type=text]`, v); await dlg(p, "ok").click(); await idle(p); }
async function target(p, n) { await p.selectOption(`${pm} .pm-dlg select`, String(n)); await dlg(p, "ok").click(); }
async function download(p, click) { const [d] = await Promise.all([p.waitForEvent("download"), click()]); const f = await d.path(); return { name: d.suggestedFilename(), text: fs.readFileSync(f, "utf8"), path: f }; }

const browser = await chromium.launch();
try {
  { /* the public page (ADDITIVE): projects */
    const p = await page(browser);
    await switchOn(p);
    check("closed, the panel costs nothing: pm-ui.js / pm-fm.js not even fetched", !asked.some((u) => /pm-(ui|fm)\.js/.test(u)) && await p.locator(pm).count() === 1);
    await p.click(`${pm} summary`);
    await p.waitForSelector(`${pm} .pm-item[data-slot="5"]`, { timeout: 20000 });
    await idle(p);
    check("opened: pm-ui.js and the adapter loaded, the 6 projects listed", asked.some((u) => /pm-ui\.js/.test(u)) && await p.locator(`${pm} .pm-item`).count() === 6);
    await shot(p, "pm-1-projects.png");
    await open(p, 1); await act(p, "save").click(); await nameIt(p, "night");
    await waitText(p, /Saved: PROJECT 2/);
    check(`SAVE into PROJECT 2 (the open one stays PROJECT 1, as on the device): "${(await row(p, 1).innerText()).replace(/\s+/g, " ")}"`, /NIGHT/.test(await row(p, 1).innerText()) && /OPEN/.test(await row(p, 0).innerText()));
    await open(p, 1); await act(p, "rename").click(); await nameIt(p, "dub night");
    check("RENAME -> DUB NIGHT", /DUB NIGHT/.test(await row(p, 1).innerText()));
    await open(p, 1); await act(p, "copy").click(); await target(p, 3); await idle(p);
    check("COPY 2 -> 4", /DUB NIGHT/.test(await row(p, 3).innerText()) && /Copied/.test(await status(p)));
    await open(p, 3); await act(p, "move").click(); await target(p, 4); await idle(p);
    check("MOVE 4 -> 5", /DUB NIGHT/.test(await row(p, 4).innerText()) && /\(empty\)/.test(await row(p, 3).innerText()));
    await open(p, 4); await act(p, "load").click(); await idle(p);
    check("LOAD PROJECT 5: now the open one", /OPEN/.test(await row(p, 4).innerText()) && !/OPEN/.test(await row(p, 1).innerText()));
    await open(p, 1); await act(p, "load").click(); await idle(p);
    await open(p, 4); await act(p, "remove").click(); await dlg(p, "ok").click(); await idle(p);
    check("DELETE PROJECT 5 (asked first)", /\(empty\)/.test(await row(p, 4).innerText()));
    await open(p, 1);
    await shot(p, "pm-2-project-actions.png");
    const jfm = await download(p, () => act(p, "download").click());
    const f = JSON.parse(jfm.text);
    check(`DOWNLOAD: ${jfm.name}: "${f.format}" v${f.version}, Studio's keys, a complete backup`, jfm.name === "JIANT-FM-project-2-DUB_NIGHT.jfm" && f.format === "jiant-fm-project" &&
          ["format", "version", "firmware", "created", "name", "gen", "web", "backup"].every((k) => k in f) && f.backup.objects.length === 35);
    await idle(p);
    await act(p, "share").click(); await idle(p);
    const shared = await p.evaluate(() => window.__shared);
    check(`SHARE: navigator.share with the File (${shared[0]?.name}, ${shared[0]?.type})`, shared.length === 1 && /\.jfm$/.test(shared[0].name) && shared[0].type === "application/json");
    await open(p, 5);
    const [fc] = await Promise.all([p.waitForEvent("filechooser"), act(p, "import").click()]);
    await fc.setFiles(jfm.path); await idle(p);
    check("IMPORT the .jfm into PROJECT 6", /DUB NIGHT/.test(await row(p, 5).innerText()) && /Imported/.test(await status(p)));

    // ------------------------------------------------------------------ the FM-1
    await p.click(`${pm} [data-act=connect]`); await idle(p);
    check(`CONNECT: "${(await p.locator(pm + " .pm-bar small").nth(1).innerText())}"`, /JIANT V10/.test(await text(p)));
    await open(p, 1); await act(p, "send").click(); await idle(p); await target(p, 2);
    const keep = await download(p, () => dlg(p, "ok").click());   // (the FM-1's PROJECT 3 replaced: a copy kept first, asked with it ticked)
    await idle(p);
    const fmName = await p.evaluate(() => { const a = window.__fm1.edServe(window.__fm1.ex, [95]); return String.fromCharCode(...a.slice(2 + 2 * 15 + 3, 2 + 2 * 15 + 15).filter((c) => c)); });
    check(`SEND TO FM-1: PROJECT 2 -> its PROJECT 3 ("${fmName}"); what it replaced kept (${keep.name})`, fmName === "DUB NIGHT" && /Sent to the FM-1/.test(await status(p)) && /project-3-FM_ONE\.jfm$/.test(keep.name));
    await open(p, 3); await act(p, "get").click(); await idle(p); await target(p, 2); await idle(p);
    check("GET FROM FM-1: its PROJECT 3 -> PROJECT 4", /DUB NIGHT/.test(await row(p, 3).innerText()) && /Got it/.test(await status(p)));
    await shot(p, "pm-3-after-fm1.png");

    // ------------------------------------------------------------------ presets and banks
    await p.click(`${pm} .pm-tabs button:nth-child(2)`);
    await p.waitForSelector(`${pm} .pm-item[data-slot="31"]`); await idle(p);
    check("PRESETS: 32 slots", await p.locator(`${pm} .pm-item`).count() === 32);
    await open(p, 2); await act(p, "save").click(); await nameIt(p, "glass");
    await open(p, 2); await act(p, "rename").click(); await nameIt(p, "glass keys");
    check(`SAVE + RENAME preset 3: "${(await row(p, 2).innerText()).replace(/\s+/g, " ")}"`, /GLASS KEYS/.test(await row(p, 2).innerText()));
    await open(p, 2); await act(p, "copy").click(); await target(p, 6); await idle(p);
    check("COPY preset 3 -> 7", /GLASS KEYS/.test(await row(p, 6).innerText()));
    await p.locator(`${pm} .pm-item[data-slot="2"] input[type=checkbox]`).check();
    await p.locator(`${pm} .pm-item[data-slot="6"] input[type=checkbox]`).check();
    const jfmb = await download(p, () => p.click(`${pm} [data-act=bank-download]`));
    const b = JSON.parse(jfmb.text);
    check(`DOWNLOAD BANK: ${jfmb.name}: "${b.format}", presets ${b.presets.map((x) => x.slot + 1)}`, /\.jfmb$/.test(jfmb.name) && b.format === "jiant-preset-bank" && b.presets.map((x) => x.slot).join() === "2,6");
    const [fc2] = await Promise.all([p.waitForEvent("filechooser"), p.click(`${pm} [data-act=bank-import]`)]);
    await fc2.setFiles(jfmb.path); await idle(p);
    await p.selectOption(`${pm} .pm-dlg select[data-src="2"]`, "24");
    await p.selectOption(`${pm} .pm-dlg select[data-src="6"]`, "-1");
    await shot(p, "pm-4-bank-import.png");
    await dlg(p, "ok").click(); await idle(p);
    check("IMPORT BANK, chosen: preset 3 -> 25, preset 7 left out", /GLASS KEYS/.test(await row(p, 24).innerText()) && /\(empty\)/.test(await row(p, 25).innerText()) && /1 presets written/.test(await status(p)));
    await p.click(`${pm} [data-act=bank-send]`); await idle(p);
    await p.selectOption(`${pm} .pm-dlg select[data-src="2"]`, "9");
    await p.selectOption(`${pm} .pm-dlg select[data-src="6"]`, "10");
    await dlg(p, "ok").click(); await idle(p);
    const fmP = await p.evaluate(() => [9, 10, 19].map((k) => window.__fm1.ex.web_test_user_preset(k)));
    check(`SEND BANK TO FM-1: into its 10, 11 (its 20 kept): ${fmP}`, fmP.join() === "1,1,1" && /2 presets written on the FM-1/.test(await status(p)));
    await p.click(`${pm} [data-act=bank-get]`); await idle(p);
    await p.selectOption(`${pm} .pm-dlg select[data-src="9"]`, "-1");
    await p.selectOption(`${pm} .pm-dlg select[data-src="10"]`, "-1");
    await p.selectOption(`${pm} .pm-dlg select[data-src="19"]`, "30");
    await dlg(p, "ok").click(); await idle(p);
    check("GET BANK FROM FM-1: its 20 (FM KEYS) -> 31", /FM KEYS/.test(await row(p, 30).innerText()));
    await open(p, 6); await act(p, "remove").click(); await dlg(p, "ok").click(); await idle(p);
    check("DELETE preset 7", /\(empty\)/.test(await row(p, 6).innerText()));
    await shot(p, "pm-5-presets.png");
    await p.context().close();
  }
  { /* a phone: the width, Spanish; and a browser without Web MIDI (iPhone): the files only */
    const p = await page(browser, { phone: true, midi: false, lang: "es-AR" });
    await switchOn(p);
    await p.click(`${pm} summary`);
    await p.waitForSelector(`${pm} .pm-item[data-slot="5"]`, { timeout: 20000 }); await idle(p);
    await open(p, 0);
    const wide = await p.evaluate(() => [document.documentElement.scrollWidth, innerWidth]);
    const t = await text(p);
    check(`phone (390 px, no Web MIDI, es): no sideways scroll (${wide}), the files only, in Spanish`, wide[0] <= wide[1] && /Guardar acá/.test(t) && /Descargar/.test(t) && !/Enviar al FM-1|Conectar/.test(t) && /no tiene Web MIDI/.test(t));
    await p.locator(pm).scrollIntoViewIfNeeded();
    await shot(p, "pm-6-phone.png");
    await p.context().close();
  }
  { /* devices.html: the SMK-37 runs felucca.wasm (the panel works), the MPC its own build (said) */
    const p = await page(browser, { url: "devices.html#smk37" });
    await p.waitForSelector(".start button"); await p.click(".start button");
    await p.waitForFunction(() => document.querySelector(".dev.on, .on"), null, { timeout: 20000 });
    await p.click(`${pm} summary`);
    await p.waitForSelector(`${pm} .pm-item[data-slot="5"]`, { timeout: 20000 }); await idle(p);
    check("devices.html SMK-37: the 6 projects listed (this browser's flash)", await p.locator(`${pm} .pm-item`).count() === 6);
    await shot(p, "pm-7-smk37.png");
    await p.evaluate(() => { location.hash = "#mpc"; });
    await p.waitForSelector(".start button:not([disabled])"); await p.click(".start button");
    await p.waitForFunction(() => /no project library/.test(document.querySelector("#pm").innerText), null, { timeout: 30000 }).catch(() => {});
    check("devices.html MPC (its own build, no editor): the panel says it has no project library", /no project library/.test(await text(p)));
    await p.context().close();
  }
} catch (e) { console.log("browser-pm:", e); fails++; }
await browser.close();
server.close();
console.log(fails ? `browser-pm: ${fails} FAILED` : "browser-pm: all ok");
process.exit(fails ? 1 : 0);
