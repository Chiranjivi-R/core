import { Flow } from "@/components/pages/about/flow";
import { Hero } from "@/components/pages/about/hero";



export function About(){
    return(
        <section className="min-h-screen bg-gradient-to-br from-black via-slate-900 to-indigo-950">
            <Hero/>
            <Flow/>
        </section>
    )
}