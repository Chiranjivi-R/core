import { Hero } from "@/components/pages/home/hero";
import CardHoverEffectDemo from "@/components/pages/home/open-source";
import { Tools } from "@/components/pages/home/tools";
import {WhatIDo } from "@/components/pages/home/whatido"


export function Home(){
    return(
        <section className="min-h-screen bg-gradient-to-br from-black via-slate-900 to-indigo-950">
            <Hero/>
            <WhatIDo />
            <Tools/>
            <CardHoverEffectDemo/>
            
        </section>
    )
}