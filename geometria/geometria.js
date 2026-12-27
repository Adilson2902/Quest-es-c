// Núcleo independente para uso local no navegador ou Node.js.
"use strict";
const laboratorio = (() => {
  const spec = {
    "id": "geometria",
    "example": "círculo;2\nretângulo;3;4\ntriângulo;3;4;5\nquadrado;4\nregular;6;2",
    "params": [
      [
        "unit",
        "Entrada",
        "m",
        [
          "cm",
          "m",
          "mm"
        ]
      ],
      [
        "out",
        "Saída",
        "m",
        [
          "cm",
          "m",
          "mm"
        ]
      ],
      [
        "scale",
        "Escala",
        1,
        0.01,
        100,
        0.01
      ],
      [
        "places",
        "Casas decimais",
        3,
        0,
        5,
        1
      ]
    ],
    "measure": 2,
    "max": 200000
  };
  function check(ok, message) {
    if (!ok) throw new Error(message);
  }
  const round = n => Math.round((n + Number.EPSILON) * 100) / 100;
  const sum = list => list.reduce((n,x) => n+x, 0);
  const fold = s => String(s).normalize("NFD").replace(/[\u0300-\u036f]/g,"").toLowerCase();
  function number(x, min=-1e9, max=1e9, integer=false) {
    const text=String(x).trim().replace(",",".");
    const n=Number(text);
    check(/^[+-]?(?:\d+\.?\d*|\.\d+)$/.test(text) && n>=min && n<=max && (!integer || Number.isInteger(n)),
      "Informe "+(integer?"um inteiro":"um número")+" de "+min+" a "+max+".");
    return n;
  }
  function lines(input, limit=500) {
    const rows=input.split(/\r?\n/).map(x=>x.trim()).filter(Boolean);
    check(rows.length && rows.length<=limit, "Informe de 1 a "+limit+" linhas não vazias.");
    return rows;
  }
  function fields(line,n,i) {
    const parts=line.split(";").map(x=>x.trim());
    check(parts.length===n && parts.every(Boolean),"Confira os "+n+" campos da linha "+(i+1)+".");
    return parts;
  }
  const pct = (n,d)=>d ? round(n*100/d) : 0;

  function compute(input, p) {
    const factors={m:1,cm:.01,mm:.001};
    const factor=factors[p.unit]*p.scale/factors[p.out];
    const fmt=x=>Number(x.toFixed(p.places));
    const figures=lines(input).map((line,i)=>{
      const type=fold(line.split(";")[0].trim());
      const size={circulo:1,quadrado:1,retangulo:2,triangulo:3,regular:2};
      check(Object.hasOwn(size,type),"Forma desconhecida na linha "+(i+1)+".");
      const [label,...args]=fields(line,size[type]+1,i);
      const [a,b,c]=args.map(v=>number(v,.00001,100000)*factor);
      let area,length;
      if(type==="circulo") { area=Math.PI*a*a; length=2*Math.PI*a; }
      if(type==="quadrado") { area=a*a; length=4*a; }
      if(type==="retangulo") { area=a*b; length=2*(a+b); }
      if(type==="triangulo") {
        length=a+b+c;
        const s=length/2;
        check(s-Math.max(a,b,c)>s*1e-12,"Triângulo impossível ou quase degenerado na linha "+(i+1)+".");
        area=Math.sqrt(s*(s-a)*(s-b)*(s-c));
      }
      if(type==="regular") {
        const n=number(args[0],3,1000,true);
        area=n*b*b/(4*Math.tan(Math.PI/n)); length=n*b;
      }
      return {label,area,length};
    });
    const total=sum(figures.map(f=>f.area)), border=sum(figures.map(f=>f.length));
    const rows=figures.map(f=>[f.label,fmt(f.length),fmt(f.area),pct(f.area,total),
      fmt(4*Math.PI*f.area/(f.length*f.length)),fmt(Math.sqrt(f.area/Math.PI))]);
    const best=figures.reduce((a,b)=>a.area>=b.area?a:b);
    return {metrics:{"Área total":fmt(total),"Contorno total":fmt(border),"Figuras":rows.length,"Área média":fmt(total/rows.length),
      "Maior área":fmt(best.area),"Unidade":p.out},cols:["Forma","Contorno ("+p.out+")","Área ("+p.out+"²)","Área (%)","Compacidade","Raio equivalente"],rows,
      note:"Maior área em "+p.out+"² · "+best.label+". A compacidade compara a área com a de um círculo de mesmo perímetro. O círculo vale 1."};
  }

  function run(input=spec.example, options={}) {
    check(typeof input==="string" && input.trim().length>0 && input.length<=spec.max,
      "Informe dados de entrada dentro do limite indicado.");
    const p={};
    for (const [key,label,value,lo,hi,step] of spec.params) {
      const raw=options[key] ?? value;
      if (Array.isArray(lo)) {
        check(lo.includes(raw),"Escolha uma opção para "+label+".");
        p[key]=raw;
      } else if (typeof value==="number") {
        p[key]=number(raw,lo,hi,step===1);
      } else {
        p[key]=String(raw).trim();
        check(p[key].length<=100,"Reduza o campo "+label+".");
      }
    }
    const output=compute(input.trim(),p);
    check(output.rows.length && output.rows.length<=5000,"A análise deve produzir de 1 a 5000 linhas.");
    check(output.rows.every(row=>row.length===output.cols.length),"A tabela tem dimensões inconsistentes.");
    check([...Object.values(output.metrics), ...output.rows.flat()].every(v=>typeof v!=="number" || Number.isFinite(v)),
      "Os valores ultrapassaram a precisão disponível.");
    return output;
  }
  function csv(cols,rows) {
    const cell=v=>{
      let s=String(v);
      if(typeof v==="string" && /^[\s\uFEFF]*[=+@-]/u.test(s)) s="'"+s;
      return '"'+s.replaceAll('"','""')+'"';
    };
    return "\uFEFF"+[cols,...rows].map(row=>row.map(cell).join(";")).join("\r\n");
  }
  function select(rows,term="",column=-1,direction=1) {
    const wanted=fold(term.trim());
    const filtered=rows.filter(row=>row.some(value=>fold(value).includes(wanted)));
    if(column>=0) filtered.sort((a,b)=>direction * (typeof a[column]==="number" && typeof b[column]==="number"
      ? a[column]-b[column] : String(a[column]).localeCompare(String(b[column]),"pt-BR",{numeric:true})));
    return filtered;
  }
  return {spec,run,csv,select};
})();
if (typeof module !== "undefined") module.exports=laboratorio;
