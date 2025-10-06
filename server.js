//Express

const express=require('express');
const app=express();

//server static files

app.use(express.static('public',{
    setHeaders:(res,path)=>{
        if(path.endsWith('.wasm')){
            res.set('Content-Type','application/wasm');
        }
    }
}));

app.listen(3000,()=>{
    console.log("Server is running on port 3000");
});