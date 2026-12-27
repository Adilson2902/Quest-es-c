const { test } = require("node:test");
const assert = require("node:assert/strict");
const { run, spec, csv, select } = require("./geometria.js");

test("cenário inicial e exportação do recorte", () => {
  const data=run();
  assert.equal(Object.keys(data.metrics).length,6);
  assert.ok(data.rows.some(row=>typeof row[spec.measure]==="number"));
  const original=structuredClone(data.rows);
  const sorted=select(data.rows,"",0,-1);
  assert.deepEqual(data.rows,original);
  assert.equal(sorted.length,original.length);
  assert.ok(csv(data.cols,sorted).startsWith("\uFEFF"));
  assert.match(csv(["A"],[["=teste"]]), /'=teste/);
  assert.deepEqual(select([["Árvore"],["Lago"]],"arvo"),[["Árvore"]]);
  assert.throws(()=>run(""));
});
test("Heron e polígonos regulares",()=>{
  const r=run("triângulo;3;4;5\nregular;4;2");
  assert.deepEqual(r.rows[0].slice(1,3),[12,6]);
  assert.deepEqual(r.rows[1].slice(1,3),[8,4]);
  assert.throws(()=>run("triangulo;1;2;3"));
});
test("escala afeta a área ao quadrado",()=>{
  const r=run("quadrado;100",{unit:"cm",scale:2});
  assert.equal(r.metrics["Área total"],4);
  assert.equal(run("círculo;1").rows[0][4],1);
});
