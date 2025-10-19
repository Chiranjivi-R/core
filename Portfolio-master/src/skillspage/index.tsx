import { Hero } from "@/components/pages/skills/hero";
import { SkillIKnow } from "@/components/pages/skills/skills";



export function Skills(){
    return(
        <section className="min-h-screen bg-gradient-to-br from-black via-slate-900 to-indigo-950">
            <Hero/>
            <SkillIKnow/>
        </section>
    )
}