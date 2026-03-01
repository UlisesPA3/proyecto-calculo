# UI y Arquitectura del Frontend

Se detalla la estructura inicial visual en React y los payloads base para la integración UI-Backend sin dependencias fuertes. Este componente actúa como Mock del visualizador y de los datos que se enviarán al servidor Node.js.

## 1. Visual Mocker (`CalculusVisualizer.jsx`)

```jsx
import React, { useState } from 'react';

export default function CalculusVisualizer() {
  const [func1, setFunc1] = useState("x^2");
  const [func2, setFunc2] = useState("x");
  const [result, setResult] = useState(null);

  const simulateCalculation = async () => {
    // Definición de Payload que se enviaría a nuestro módulo central Node.js
    const requestPayload = {
      operation: "area_between_curves",
      f1_expr: func1,
      f2_expr: func2,
      lower_limit: 0,
      upper_limit: 1,
      precision_n: 1000
    };

    console.log("-> Payload enviado para evaluar el área:", requestPayload);
    
    // Simulación de interacción con el backend y latencia de base de datos
    setTimeout(() => {
      setResult({
          calculated_area: 0.166666,
          status: "success",
          saved_id: "uuid-1234-xyz"
      });
    }, 800);
  };

  return (
    <div className="p-6 bg-slate-900 text-white rounded-xl shadow-2xl max-w-lg mx-auto mt-10 font-sans">
      <h2 className="text-2xl font-bold mb-4 bg-gradient-to-r from-blue-400 to-green-400 text-transparent bg-clip-text">
        Integral Calculus Engine
      </h2>
      
      <div className="flex gap-4 mb-4">
        <label className="flex flex-col flex-1">
          <span className="text-sm font-semibold mb-1 text-slate-300">Curva f1(x)</span>
          <input className="text-slate-900 p-2 rounded-md focus:outline-none focus:ring-2 focus:ring-blue-500" 
                 value={func1} onChange={e => setFunc1(e.target.value)} />
        </label>
        <label className="flex flex-col flex-1">
          <span className="text-sm font-semibold mb-1 text-slate-300">Curva f2(x)</span>
          <input className="text-slate-900 p-2 rounded-md focus:outline-none focus:ring-2 focus:ring-blue-500" 
                 value={func2} onChange={e => setFunc2(e.target.value)} />
        </label>
      </div>
      
      <button onClick={simulateCalculation} 
              className="w-full bg-blue-600 hover:bg-blue-500 transition-colors px-4 py-3 rounded-md font-semibold text-lg cursor-pointer shadow-md active:bg-blue-700">
        Calcular Área entre Curvas
      </button>
      
      {result && (
        <div className="mt-6 p-4 bg-slate-800 rounded-lg border border-slate-700 transition-all opacity-100">
          <p className="text-green-400 font-mono text-lg">Área Calculada: {result.calculated_area}</p>
          <p className="text-xs text-slate-400 mt-2">✅ Sesión registrada en Supabase (ref: {result.saved_id})</p>
        </div>
      )}
    </div>
  );
}
```

## 2. API JSON Payloads (Formato de Intercambio)

Estos modelos detallan el formato exacto de comunicación con el backend (por ejemplo en Express.js).

### Request: Área entre 2 Funciones
```json
{
  "operation": "area",
  "f1_expression": "x^2",
  "f2_expression": "x",
  "interval": [0, 1]
}
```

### Request: Fracciones Parciales
```json
{
  "operation": "partial_fractions",
  "numerator": "1",
  "denominator": "(x - 1)*(x + 1)"
}
```
