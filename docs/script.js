const NAMES = [
  "Fountain",
  "Secret Shop",
  "Top Lane",
  "Mid Lane",
  "Bot Lane",
  "Jungle",
];
const EDGES = [
  [0, 1, 8],
  [0, 3, 10],
  [0, 4, 12],
  [0, 2, 14],
  [1, 2, 5],
  [1, 3, 9],
  [2, 3, 7],
  [2, 5, 8],
  [3, 4, 7],
  [3, 5, 5],
  [4, 5, 6],
];
const POS = [
  [60, 250],
  [60, 50],
  [200, 40],
  [220, 150],
  [200, 260],
  [370, 150],
];
const CAT = [
  { id: 1, nama: "Boots of Speed", harga: 500, secret: false },
  { id: 2, nama: "Mystic Staff", harga: 2700, secret: true },
  { id: 3, nama: "Tango", harga: 90, secret: false },
  { id: 4, nama: "Magic Stick", harga: 200, secret: false },
];
const V = 6,
  MAXI = 6;
let heroes = [],
  queue = [],
  nextReq = 1,
  courier = { lokasi: 0, level: 0, total: 0 },
  hl = [];
const $ = (id) => document.getElementById(id);
const esc = (s) =>
  String(s).replace(
    /[&<>"]/g,
    (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" })[c],
  );
const adj = Array.from({ length: V }, () => []);
EDGES.forEach(([a, b, w]) => {
  adj[a].push([b, w]);
  adj[b].push([a, w]);
});

function route(a, b) {
  const d = Array(V).fill(1e9),
    pv = Array(V).fill(-1),
    used = Array(V).fill(false);
  d[a] = 0;
  for (let k = 0; k < V; k++) {
    let u = -1;
    for (let i = 0; i < V; i++) if (!used[i] && (u < 0 || d[i] < d[u])) u = i;
    if (u < 0 || d[u] >= 1e9) break;
    used[u] = true;
    for (const [t, w] of adj[u])
      if (!used[t] && d[u] + w < d[t]) {
        d[t] = d[u] + w;
        pv[t] = u;
      }
  }
  if (d[b] >= 1e9) return null;
  const path = [];
  for (let u = b; u !== -1; u = pv[u]) path.unshift(u);
  return { jarak: d[b], path };
}
const rs = (r) =>
  r ? r.path.map((i) => NAMES[i]).join(" → ") : "Tidak ada rute";
function say(t, ok) {
  const m = $("msg");
  m.textContent = t;
  m.className = ok ? "ok" : "bad";
}
const findHero = (id) => heroes.find((h) => h.id === id);

const TABS = [
  ["hero", "Hero"],
  ["buy", "Beli item"],
  ["queue", "Antrean"],
  ["inv", "Inventory"],
  ["map", "Peta dan rute"],
  ["cour", "Courier"],
];
$("nav").innerHTML = TABS.map(
  ([k, t]) => `<button data-t="${k}">${t}</button>`,
).join("");
function tab(k) {
  document
    .querySelectorAll("section")
    .forEach((s) => s.classList.toggle("on", s.id === "p-" + k));
  document
    .querySelectorAll("nav button")
    .forEach((b) => b.classList.toggle("on", b.dataset.t === k));
}
$("nav").onclick = (e) => {
  if (e.target.dataset.t) {
    tab(e.target.dataset.t);
    say("", true);
  }
};
const locOpts = NAMES.map(
  (n, i) => `<option value="${i}">${i} – ${n}</option>`,
).join("");
["hlc", "ra", "rb"].forEach((i) => ($(i).innerHTML = locOpts));
$("rb").value = 3;

function render() {
  const q = $("hq").value;
  const list = q === "" ? heroes : heroes.filter((h) => h.id === +q);
  $("heroList").innerHTML = list.length
    ? `<table><tr><th>ID</th><th>Nama</th><th>Gold</th><th>Lokasi</th><th>Slot</th><th></th></tr>` +
      list
        .map(
          (h) =>
            `<tr><td>${h.id}</td><td>${esc(h.nama)}</td><td>${h.gold}</td><td>${NAMES[h.lokasi]}</td><td>${h.items.length}/${MAXI}</td><td><button class="s" data-del="${h.id}">Hapus</button></td></tr>`,
        )
        .join("") +
      `</table>`
    : `<p class="empty">${heroes.length ? "Hero tidak ditemukan." : "Belum ada hero. Tambahkan hero pertama di atas."}</p>`;
  const opts = heroes
    .map(
      (h) =>
        `<option value="${h.id}">${h.id} – ${esc(h.nama)} (${h.gold} gold)</option>`,
    )
    .join("");
  ["bh", "uh"].forEach((i) => {
    const v = $(i).value;
    $(i).innerHTML = opts || "<option value=''>Belum ada hero</option>";
    if (v) $(i).value = v;
  });
  $("cat").innerHTML = CAT.map(
    (i) =>
      `<div><strong>${i.nama}</strong><br>${i.harga} gold <span class="tag">${i.secret ? "Secret Shop" : "Base"}</span><br><button class="b" data-buy="${i.id}" style="margin-top:8px">Beli</button></div>`,
  ).join("");
  $("qList").innerHTML = queue.length
    ? `<table><tr><th>Request</th><th>Hero</th><th>Item</th><th>Status</th></tr>` +
      queue
        .map(
          (r) =>
            `<tr><td>R${r.id}</td><td>${r.hero}</td><td>${r.item.nama}</td><td>Menunggu</td></tr>`,
        )
        .join("") +
      `</table>`
    : `<p class="empty">Antrean kosong. Beli item untuk membuat request.</p>`;
  $("inv").innerHTML = heroes.length
    ? heroes
        .map(
          (h) =>
            `<div class="hc"><strong>${esc(h.nama)}</strong> (ID ${h.id}) · ${h.items.length}/${MAXI} slot · ${h.gold} gold<ul>` +
            (h.items.length
              ? h.items
                  .map(
                    (i) =>
                      `<li><span>${i.nama}</span><span><button class="s" data-sell="${h.id}:${i.id}">Jual ${i.harga >> 1}</button> <button class="s" data-drop="${h.id}:${i.id}">Buang</button></span></li>`,
                  )
                  .join("")
              : `<li class="empty">Inventory kosong</li>`) +
            `</ul></div>`,
        )
        .join("")
    : `<p class="empty">Belum ada hero.</p>`;
  $("cst").textContent =
    `Lokasi: ${NAMES[courier.lokasi]} · Level: ${courier.level} · Total berhasil: ${courier.total}`;
  drawMap();
}
function drawMap() {
  const on = new Set();
  for (let i = 0; i < hl.length - 1; i++) {
    on.add(hl[i] + "-" + hl[i + 1]);
    on.add(hl[i + 1] + "-" + hl[i]);
  }
  let s = "";
  EDGES.forEach(([a, b, w]) => {
    const h = on.has(a + "-" + b);
    const [x1, y1] = POS[a],
      [x2, y2] = POS[b];
    s += `<line x1="${x1}" y1="${y1}" x2="${x2}" y2="${y2}" stroke="${h ? "var(--acc)" : "var(--line)"}" stroke-width="${h ? 4 : 2}"/><text x="${(x1 + x2) / 2}" y="${(y1 + y2) / 2 - 4}" fill="var(--mut)" font-size="11" text-anchor="middle">${w}</text>`;
  });
  POS.forEach(([x, y], i) => {
    const h = hl.includes(i);
    s += `<circle cx="${x}" cy="${y}" r="14" fill="${h ? "var(--acc)" : "var(--panel)"}" stroke="var(--acc)" stroke-width="2"/><text x="${x}" y="${y + 4}" text-anchor="middle" font-size="12" font-weight="700" fill="${h ? "var(--onacc)" : "var(--tx)"}">${i}</text><text x="${x}" y="${y + 30}" text-anchor="middle" font-size="12" fill="var(--tx)">${NAMES[i]}</text>`;
  });
  $("map").innerHTML = s;
}

$("addHero").onclick = () => {
  const id = +$("hid").value,
    nama = $("hnm").value.trim(),
    gold = +$("hgd").value,
    lokasi = +$("hlc").value;
  if (
    !Number.isInteger(id) ||
    id <= 0 ||
    !nama ||
    !Number.isInteger(gold) ||
    gold < 0
  )
    return say(
      "Isi ID (bilangan bulat positif), nama, dan gold (0 atau lebih).",
    );
  if (findHero(id)) return say("ID " + id + " sudah dipakai.");
  heroes.unshift({ id, nama, gold, lokasi, items: [] });
  $("hid").value = "";
  $("hnm").value = "";
  say("Hero " + nama + " ditambahkan.", true);
  render();
};
$("hq").oninput = render;
$("heroList").onclick = (e) => {
  const id = +e.target.dataset.del;
  if (!id) return;
  if (queue.some((r) => r.hero === id))
    return say("Hero tidak bisa dihapus: masih ada request aktif.");
  heroes = heroes.filter((h) => h.id !== id);
  say("Hero dihapus.", true);
  render();
};
$("cat").onclick = (e) => {
  const iid = +e.target.dataset.buy;
  if (!iid) return;
  const h = findHero(+$("bh").value);
  if (!h) return say("Pilih hero dulu.");
  const it = CAT.find((i) => i.id === iid);
  if (h.gold < it.harga)
    return say(
      `Gold ${esc(h.nama)} kurang untuk ${it.nama} (butuh ${it.harga}).`,
    );
  queue.push({ id: nextReq++, hero: h.id, item: it });
  h.gold -= it.harga;
  say(`Request R${nextReq - 1} masuk: ${it.nama} untuk ${h.nama}.`, true);
  render();
};
$("proc").onclick = () => {
  const lg = $("log");
  lg.hidden = false;
  if (!queue.length) {
    lg.textContent = "Antrean kosong.";
    return;
  }
  const r = queue.shift(),
    h = findHero(r.hero);
  if (!h) {
    lg.textContent = "Gagal: hero tidak ada.";
    render();
    return;
  }
  const shop = r.item.secret ? 1 : 0,
    a = route(courier.lokasi, shop),
    b = route(shop, h.lokasi);
  if (h.items.length >= MAXI || !a || !b) {
    h.gold += r.item.harga;
    lg.textContent =
      "Gagal: slot penuh atau rute tidak tersedia. Gold dikembalikan.";
    say("Pengiriman gagal.");
    render();
    return;
  }
  h.items.unshift(r.item);
  courier.lokasi = h.lokasi;
  courier.total++;
  const t = (a.jarak + b.jarak) / (courier.level ? 2 : 1);
  hl = [...a.path, ...b.path];
  lg.textContent = `R${r.id} – ${r.item.nama} | Berhasil\nRute ke toko: ${rs(a)}\nRute ke hero: ${rs(b)}\nWaktu: ${t} detik`;
  say("Pengiriman berhasil.", true);
  render();
};
$("inv").onclick = (e) => {
  const d = e.target.dataset;
  const k = d.sell || d.drop;
  if (!k) return;
  const [hid, iid] = k.split(":").map(Number),
    h = findHero(hid),
    idx = h.items.findIndex((i) => i.id === iid);
  if (idx < 0) return;
  const it = h.items[idx];
  h.items.splice(idx, 1);
  if (d.sell) {
    h.gold += it.harga >> 1;
    say(`${it.nama} dijual, +${it.harga >> 1} gold.`, true);
  } else say(it.nama + " dibuang.", true);
  render();
};
$("go").onclick = () => {
  const r = route(+$("ra").value, +$("rb").value);
  hl = r ? r.path : [];
  $("rres").textContent = r ? `${rs(r)} = ${r.jarak} detik` : "Tidak ada rute";
  drawMap();
};
$("upg").onclick = () => {
  const h = findHero(+$("uh").value);
  if (!h) return say("Pilih hero pembayar.");
  if (courier.level) return say("Courier sudah di-upgrade.");
  if (h.gold < 1000) return say("Gold tidak cukup (butuh 1000).");
  h.gold -= 1000;
  courier.level = 1;
  say("Upgrade berhasil. Waktu kirim kini setengahnya.", true);
  render();
};
tab("hero");
render();
