#include "components/comp.hpp"
#include <artcode.hpp>

// This code documents how to creat shapes and add methods(attributes) to the shapes
// to transform or define how they appear in the artboard
int main() {
    // Setting a background color for the artboard
    Art::BackgroundColor("#FFFFFF");
    // basic quad example i.e a square
    // since sq is declared first, this shape will be at the front while the remaining
    // shapes will be behind, 500 is the max shape instances allowed so users can create
    // upto 500 shapes to reach the limit
    Art::Quad sq;
    sq.geometry(50, 50, 100, 100);
    sq.color("#BE1A1A");

    // Another example of a quad with different geometry and other shape attributes
    // looking at the style method, settign the fill to false makes it an annular
    // shape and with it you can provide the stroke size of it
    // Art::Quad qd;
    // qd.geometry({100.0f, 100.0f}, 100.0f, 100.0f);
    // qd.style(false, 20.0f);
    // another form of style where rotate is provided though if you dont have to
    // rotate the shape then you dont have to set anything for it
    // qd.style({.fill = false, .stroke = 20.0f, .rotate = 45});
    // change the opacity of the shape color where opacity ranges from 0.0 to 1.0
    // qd.color("#BE1A1A", 0.8f);

    // An example of a distorted quad, shapes can be distorted by calling the distort
    // method and setting it to true will enable distorting the 8 indices (control points)
    // of a shape that is formed in a quad mesh. The control points starts at index 0 (0
    // base) and ends at index 7 in a clockwise order where index 0 starts at top left.
    // When enabled distort method can call the odd or even method where you can provide
    // the odd/even index to it, chaining it to the distort method as seen in the example.
    // The distort follows the Photoshop way of distorting where odd indices can only
    // move their represented axis i.e 1, 5 for x axis and 3, 7 for y axis while even can
    // represent the corners of the mesh and can manipulate both axis
    Art::Quad rc;
    rc.geometry({100, 300}, 300, 100);
    rc.style({.fill = false, .stroke = 20.0f});
    rc.distort(true).odd(3, 100).even(0, {-100, -100});
    rc.color("#FFD400");

    // Circle with opacity
    Art::Circle cr;
    cr.geometry({700, 500}, 300);
    cr.distort(true).even(6, {-100, 300});
    cr.color("#5B7E3C", 0.5);

    // Triangles are created base on its vertices v0, v1 and v2 as provided by
    // the geometry method, making the triangle free to shape and depends on what
    // triangle the user wants i.e the code below is a right triangle rotated in 45 degrees
    Art::Triangle tr;
    tr.geometry({300, 200}, {300, 600}, {500, 600});
    tr.style({.rotate = 45});
    tr.color("#EC6530");

    // Pen has different approach for positioning, for a pen it needs a point A and B to
    // connect while curve method is the amount of curve the line needs to bend.
    // The pen follows Photoshop/Illustrator, the idea is the curve method NEEDS to be
    // called in between points as shown in the example below
    Art::Pen pn;
    // if fill == true then it is the user's responsibility
    // to close the pen to create a filled shape
    // pn.style({.fill = true});
    pn.color("#3730AA");
    pn.point(200, 50);  // point A
    pn.curve(600, -50); // handle, amount of curve applied to the line
    pn.point(300, 600); // point B
    // closes pen to create a filled shape
    // pn.point(200, 50);
    // distort can still be applied
    // pn.distort(true).odd(5, 300);

    // draw method is called always at the end of all shape instances
    // and is responsible for rendering all defined shape instances
    Art::Draw();

    return 0;
};
